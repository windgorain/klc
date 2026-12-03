/******************************************************************************
* Copyright (C), Xingang.Li
* Author: Xingang.Li  Version: 1.0
* Date: 2026-10-20
* Description: door bell: 需要先敲门才允许访问本机
******************************************************************************/
#include "utl/ulc_user.h"
#include "utl/jhash_utl.h"
#include "utl/mybpf_xdp_def.h"
#include "utl/mybpf_xdp_ret.h"
#include "utl/array_bit_opt.h"
#include "utl/spinlock_utl.h"
#include "bpf/tcp_bpf.h"
#include "bpf/udp_bpf.h"
#include "spf/klc/klc_sym.h"

#define CUCKOO_ARRAY_BUCKET_NUM   (1024*64)
#define CUCKOO_ARRAY_BUCKET_DEPTH (16)

#define DOORBELL_KNOCK_PORT_DFT 8081
#define DOORBELL_OLD_AGE (24 * 60 * 60) /* 老化时间, 秒 */

typedef struct {
    U32 sip; /* 网络序 */
    U32 last_second; /* 上次敲门时间, 单位秒 */
}DOORBELL_SIP_S;

typedef struct {
    U32 port_bitmap[65536/32];
}DOORBELL_PORTS_S;

static U32 _cuckoo_array_hash_by_node(DOORBELL_SIP_S *node);
static int _cuckoo_array_cmp(DOORBELL_SIP_S *node, U32 *key);
static BOOL_T _cuckoo_array_is_vaild(DOORBELL_SIP_S *node);

static DOORBELL_SIP_S g_cuckoo_array[CUCKOO_ARRAY_BUCKET_NUM][CUCKOO_ARRAY_BUCKET_DEPTH];
static char g_doorbell_passwd[64]; /* 敲门密码 */
static int g_doorbell_passwd_len = 0;
static U16 g_doorbell_knock_port = 0; /* 敲门端口 */
static DOORBELL_PORTS_S g_doorbell_ports;
static SPINLOCK_S g_doorbell_lock;

#include "utl/cuckoo_array.h"

/* 删除一个节点 */
static inline void _doorbell_del(DOORBELL_SIP_S *n)
{
    n->sip = 0;
}

static U32 _cuckoo_array_hash_by_node(DOORBELL_SIP_S*node)
{
    return JHASH_Word(node->sip, 0);
}

static int _cuckoo_array_cmp(DOORBELL_SIP_S *node, U32 *key)
{
    if (node->sip == *key) {
        return 0;
    }

    return 1;
}

static BOOL_T _cuckoo_array_is_vaild(DOORBELL_SIP_S *node)
{
    if (! node->sip) {
        return FALSE;
    }

    U32 now_second = bpf_ktime_get_ns() / (1000ULL*1000ULL*1000ULL);
    if ((now_second - node->last_second) > DOORBELL_OLD_AGE) { /* 超过一天了, 也无效了 */
        _doorbell_del(node);
        return FALSE;
    }

    return TRUE;
}

/* 查找sip对应的node */
static DOORBELL_SIP_S * _doorbell_find(U32 hash, U32 sip)
{
    int index = CUCKOO_ARRAY_Find(hash, &sip);
    return CUCKOO_ARRAY_Index2Node(index);
}

/* 添加一个节点 */
static DOORBELL_SIP_S * _doorbell_add(U32 hash, U32 sip)
{
    DOORBELL_SIP_S node = {0};
    node.sip = sip;
    int index = CUCKOO_ARRAY_Add(hash, &node);
    return CUCKOO_ARRAY_Index2Node(index);
}

static BOOL_T _doorbell_check(void *payload, void *payload_end)
{
    int payload_len = payload_end - payload;

    if (payload_len <= g_doorbell_passwd_len) {
        return FALSE;
    }

    /* 查找path起始符 */
    void *start = strnchr(payload, payload_len, '/');
    if (! start) {
        return FALSE;
    }

    start ++;

    /* 查找path结束符 */
    void *line_end = strnchr(start, payload_end - start, ' ');
    if (! line_end) {
        line_end = strnchr(start, payload_end - start, '\t');
        if (! line_end) {
            return FALSE;
        }
    }

    int passwd_len = line_end - start;

    if (g_doorbell_passwd_len != passwd_len) { 
        return FALSE;
    }

    if (passwd_len) {
        if (0 != memcmp(start, g_doorbell_passwd, passwd_len)) {
            return FALSE;
        }
    }

    return TRUE;
}

static void _doorbell_update_node_locked(U32 hash, U32 sip)
{
    DOORBELL_SIP_S *n = _doorbell_find(hash, sip);
    if (! n) {
        n = _doorbell_add(hash, sip);
    }

    if (n) {
        n->last_second = bpf_ktime_get_ns() / (1000ULL*1000ULL*1000ULL);
    }
}

static void _doorbell_update_node(IP_HEAD_S *iphdr)
{
    U32 sip = iphdr->unSrcIp.uiIp;
    U32 hash = JHASH_Word(sip, 0);

    SpinLock_Lock(&g_doorbell_lock);
    _doorbell_update_node_locked(hash, sip);
    SpinLock_UnLock(&g_doorbell_lock);
}

static int _doorbell_knock_data_in(void *payload, int payload_len, OUT void *reply, int reply_size, void *ud)
{
    IP_HEAD_S *iphdr = ud;

    if (! _doorbell_check(payload, payload + payload_len)) {
        return -1;
    }

    _doorbell_update_node(iphdr);
    
    int reply_len = snprintf(reply, reply_size,
            "HTTP/1.1 200 OK\r\n"
            "Connection: keep-alive\r\n"
            "Content-Length: 5\r\n\r\n" 
            "OK!\r\n");

    if (reply_len >= reply_size) {
        return -1;
    }

    return reply_len;
}

static int _doorbell_knock_doorbell(MYBPF_XDP_BUFF_S *ctx, IP_HEAD_S *iphdr, TCP_HEAD_S *tcphdr)
{
    return ulc_namefunc_run(MYBPF_XDP_DROP, "xdptcp.input", ctx, iphdr, tcphdr, _doorbell_knock_data_in, iphdr);
}

static BOOL_T _doorbell_is_permit_locked(U32 hash, U32 sip, U32 now_second)
{
    DOORBELL_SIP_S *n = _doorbell_find(hash, sip);
    if (! n) {
        return FALSE;
    }

    if ((now_second - n->last_second) > DOORBELL_OLD_AGE) { /* 超过一天了, 需要重新敲门 */
        _doorbell_del(n);
        return FALSE;
    }

    return TRUE;
}

static BOOL_T _doorbell_is_permit(U32 sip)
{
    U32 hash = JHASH_Word(sip, 0);
    U32 now_second = bpf_ktime_get_ns() / (1000ULL*1000ULL*1000ULL);

    SpinLock_Lock(&g_doorbell_lock);
    BOOL_T permit = _doorbell_is_permit_locked(hash, sip, now_second);
    SpinLock_UnLock(&g_doorbell_lock);

    return permit;
}

static int _doorbell_do_filter(IP_HEAD_S *iphdr)
{
    if (_doorbell_is_permit(iphdr->unSrcIp.uiIp)) {
        return MYBPF_XDP_PASS;
    }

    return MYBPF_XDP_DROP;
}

static int _doorbell_input(MYBPF_XDP_BUFF_S *ctx)
{
    U16 port = 0;
    U8 *data = (void*)ctx->data;
    U8 *data_end = (void*)ctx->data_end;

    IP_HEAD_S *iphdr = IPBPF_GetIPHeaderFromEth(data, data_end);
    TCP_HEAD_S *tcphdr = TCPBPF_GetTcpHeaderFromIP(iphdr, data_end);
    UDP_HEAD_S *udphdr = UDPBPF_GetUdpHeaderFromIP(iphdr, data_end);

    if ((! tcphdr) && (! udphdr)) { /* 只拦截TCP和UDP */
        return MYBPF_XDP_PASS;
    }

    if (tcphdr && tcphdr->usDstPort == g_doorbell_knock_port) {
        return _doorbell_knock_doorbell(ctx, iphdr, tcphdr);
    }

    if (tcphdr) {
        port = tcphdr->usDstPort;
    } else {
        port = udphdr->usDstPort;
    }

    if (! ArrayBit_Test(g_doorbell_ports.port_bitmap, port)) {
        return MYBPF_XDP_PASS;
    }

    if (tcphdr && (! TCP_FLAG_IS_SYN(tcphdr->ucFlag))) {
        return MYBPF_XDP_PASS; /* tcp只处理syn报文 */
    }

    return _doorbell_do_filter(iphdr);
}

/* 报文入口 */
SEC_EVOB(SPF_EVOB_EV_XDP, 2000010)
static int _doorbell_xdp_fwd(SPF_EVOB_CTX_S *ev, MYBPF_XDP_BUFF_S *ctx)
{
    int ret = _doorbell_input(ctx);
    if ((ret == MYBPF_XDP_TX) || (ret == MYBPF_XDP_DROP)) {
        ev->stop = 1;
    }
    return ret;
}

static void _doorbell_cmd_help(char *buf, int buf_size)
{
    snprintf(buf, buf_size, "Usage:\n"
            " show port                     - show port range which need doorbell\n"
            " show checkport                - show checkport\n"
            " password STRING               - set password\n"
            " checkport PORT                - use this port to check password\n"
            " add port min-port [max-port]  - add port range\n"
            " del port min-port [max-port]  - del port range\n"
            " set port min-port [max-port]  - set port range\n");
}

static void _doorbell_show_ports(OUT char *buf, int buf_size)
{
    int i;
    int len = 0;
    int count = 0;
    U16 begin = 0;
    char line_first = ' ';

    for (i=1; i<65536; i++) {
        if (buf_size < len + 50) {
            break;
        }

        if (ArrayBit_Test(g_doorbell_ports.port_bitmap, htons(i))) {
            if (! begin) {
                begin = i;
            }
            continue;
        } else if (begin) {
            if (begin + 1 == i) {
                len += snprintf(buf + len, buf_size - len, "%c%u", line_first, begin);
            } else {
                len += snprintf(buf + len, buf_size - len, "%c%u-%u", line_first, begin, i-1);
            }
            line_first = ',';
            begin = 0;
            count ++;
            if (count % 8 == 0) {
                len += snprintf(buf + len, buf_size - len, "\n");
                line_first = ' ';
            }
        }
    }

    if (begin) {
        if (begin == 65535) {
            len += snprintf(buf + len, buf_size - len, "%c65535", line_first);
        } else {
            len += snprintf(buf + len, buf_size - len, "%c%u-65535", line_first, begin);
        }
    }

    snprintf(buf + len, buf_size - len, "\n");
}

static void _doorbell_show_checkport(OUT char *buf, int buf_size)
{
    snprintf(buf, buf_size, "%u\n", ntohs(g_doorbell_knock_port));
}

static void _doorbell_cmd_set_passwrod(int argc, char **argv)
{
    if (argc < 3) {
        return;
    }

    char *pwd = argv[2];

    strlcpy(g_doorbell_passwd, pwd, sizeof(g_doorbell_passwd));
    g_doorbell_passwd_len = strlen(g_doorbell_passwd);
}

static void _doorbell_cmd_set_checkport(int argc, char **argv)
{
    if (argc < 3) {
        return;
    }

    U16 port = atoi(argv[2]);

    if (! port) {
        port = DOORBELL_KNOCK_PORT_DFT;
    }

    g_doorbell_knock_port = htons(port);
}

static void _doorbell_add_ports(U16 min_port, U16 max_port)
{
    for (int i=min_port; i<=max_port; i++) {
        ArrayBit_Set(g_doorbell_ports.port_bitmap, htons(i));
    }
}

static void _doorbell_set_ports(U16 min_port, U16 max_port)
{
    memset(&g_doorbell_ports, 0, sizeof(DOORBELL_PORTS_S));
    _doorbell_add_ports(min_port, max_port);
}

static void _doorbell_del_ports(U16 min_port, U16 max_port)
{
    for (int i=min_port; i<=max_port; i++) {
        ArrayBit_Clr(g_doorbell_ports.port_bitmap, htons(i));
    }
}

static void _doorbell_cmd_set_ports(int argc, char **argv, char *output_buf, int buf_size)
{
    char *min_port_str = (argc > 3) ? argv[3] : "0";
    char *max_port_str = (argc > 4) ? argv[4] : min_port_str;
    U16 min_port = atoi(min_port_str);
    U16 max_port = atoi(max_port_str);

    if (max_port < min_port) {
        U16 tmp = min_port;
        min_port = max_port;
        max_port = tmp;
    }

    _doorbell_set_ports(min_port, max_port);
}

static void _doorbell_cmd_add_ports(int argc, char **argv, char *output_buf, int buf_size)
{
    char *min_port_str = (argc > 3) ? argv[3] : "0";
    char *max_port_str = (argc > 4) ? argv[4] : min_port_str;

    U16 min_port = atoi(min_port_str);
    U16 max_port = atoi(max_port_str);

    if (max_port < min_port) {
        U16 tmp = min_port;
        min_port = max_port;
        max_port = tmp;
    }

    _doorbell_add_ports(min_port, max_port);
}

static void _doorbell_cmd_del_ports(int argc, char **argv, char *output_buf, int buf_size)
{
    char *min_port_str = (argc > 3) ? argv[3] : "0";
    char *max_port_str = (argc > 4) ? argv[4] : min_port_str;
    U16 min_port = atoi(min_port_str);
    U16 max_port = atoi(max_port_str);

    if (max_port < min_port) {
        U16 tmp = min_port;
        min_port = max_port;
        max_port = tmp;
    }

    _doorbell_del_ports(min_port, max_port);
}

static int _doorbell_cmd(int argc, char **argv, char *output_buf, int buf_size)
{
    if (argc < 3) {
        _doorbell_cmd_help(output_buf, buf_size);
        return -1;
    }

    if ((strcmp(argv[1], "show")== 0) && (strcmp(argv[2], "port") == 0)) {
        _doorbell_show_ports(output_buf, buf_size);
    } else if ((strcmp(argv[1], "show")== 0) && (strcmp(argv[2], "checkport") == 0)) {
        _doorbell_show_checkport(output_buf, buf_size);
    } else if (strcmp(argv[1], "password")== 0) {
        _doorbell_cmd_set_passwrod(argc, argv);
    } else if (strcmp(argv[1], "checkport")== 0) {
        _doorbell_cmd_set_checkport(argc, argv);
    } else if ((strcmp(argv[1], "set")== 0) && (strcmp(argv[2], "port") == 0)) {
        _doorbell_cmd_set_ports(argc, argv, output_buf, buf_size);
    } else if ((strcmp(argv[1], "add")== 0) && (strcmp(argv[2], "port") == 0)) {
        _doorbell_cmd_add_ports(argc, argv, output_buf, buf_size);
    } else if ((strcmp(argv[1], "del")== 0) && (strcmp(argv[2], "port") == 0)) {
        _doorbell_cmd_del_ports(argc, argv, output_buf, buf_size);
    } else {
        _doorbell_cmd_help(output_buf, buf_size);
        return -1;
    }

    return 0;
}

SEC(".spf.cmd/cmd_main")
int _doorbell_cmd_main(int argc, char **argv, char *output_buf, int buf_size)
{
    return _doorbell_cmd(argc, argv, output_buf, buf_size);
}

static int _doorbell_event_init(void)
{
    g_doorbell_knock_port = htons(DOORBELL_KNOCK_PORT_DFT);
    SpinLock_Init(&g_doorbell_lock);
    return 0;
}

SEC(SPF_SEC_EVENT)
int _doorbell_event(U32 event)
{
    switch (event) {
        case SPF_EVENT_INIT:
            return _doorbell_event_init();
    }
    return 0;
}

