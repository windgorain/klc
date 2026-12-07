/******************************************************************************
* Copyright (C), Xingang.Li
* Author: Xingang.Li  Version: 1.0
* Date: 2026-10-12
* Description: 
******************************************************************************/
#ifndef _KLC_SYM_SKB_H_
#define _KLC_SYM_SKB_H_

#include "spf/spf_string.h"
#include "klc_sym_refcount.h"

#ifdef __cplusplus
extern "C" {
#endif

#ifndef PACKET_HOST
#define PACKET_HOST		    0		/* To us		*/
#define PACKET_BROADCAST	1		/* To all		*/
#define PACKET_MULTICAST	2		/* To group		*/
#define PACKET_OTHERHOST	3		/* To someone else 	*/
#define PACKET_OUTGOING		4		/* Outgoing of any type */
#define PACKET_LOOPBACK		5		/* MC/BRD frame looped back */
#define PACKET_USER		    6		/* To user space	*/
#define PACKET_KERNEL		7		/* To kernel space	*/
#define PACKET_FASTROUTE	6		/* Fastrouted frame	*/
#endif

#ifndef CHECKSUM_NONE
#define CHECKSUM_NONE		0
#define CHECKSUM_UNNECESSARY	1
#define CHECKSUM_COMPLETE	2
#define CHECKSUM_PARTIAL	3
#endif

#define LL_MAX_HEADER   128
#define NET_SKB_PAD	    32

struct sk_buff;

/*
 *	Increase the headroom of an empty &sk_buff by reducing the tail
 *	room. This is only allowed for an empty buffer.
 *  将skb->data += len; skb->tail += len;
 */
static inline void skb_reserve(struct sk_buff *skb, int len)
{
    static void (*skb_reserve_fn)(void *, int) = NULL;
    if (! skb_reserve_fn) { 
        skb_reserve_fn = ulc_sys_get_sym("skb_reserve");
        if (! skb_reserve_fn) {
            return;
        }
    }

    if (klc_is_sys32()) {
        U64 p1 = (U32)(long)skb; p1 |= (((U64)len) << 32);
        void (*skb_reserve_fn32)(U64) = (void*)skb_reserve_fn;
        skb_reserve_fn32(p1);
    } else {
        skb_reserve_fn(skb, len);
    }
}

/* 底层的skb创建函数 */
static inline struct sk_buff * alloc_skb(unsigned int size, unsigned int priority)
{
    static void * (*alloc_skb_fn)(unsigned int, unsigned int) = NULL;
    if (! alloc_skb_fn) {
        alloc_skb_fn = ulc_sys_get_sym("alloc_skb");
        if (! alloc_skb_fn) {
            return NULL;
        }
    }

    if (klc_is_sys32()) {
        U64 p1 = size; p1 |= (((U64)priority) << 32);
        void * (*alloc_skb_fn32)(U64) = (void*)alloc_skb_fn;
        return alloc_skb_fn32(p1);
    } else {
        return alloc_skb_fn(size, priority);
    }
}

/* 将klc_gfp_flag转换成内核gfp_flag后调用alloc_skb */
static inline struct sk_buff * klc_alloc_skb(unsigned int size, U32 klc_gfp_flag)
{
    return alloc_skb(size, klc_gfp_flags(klc_gfp_flag));
}

/* 创建一个skb, 自动增加一个head room: LL_MAX_HEADER  */
static inline struct sk_buff * klc_create_skb(unsigned int size, U32 klc_gfp_flag)
{
    struct sk_buff *skb = klc_alloc_skb(size + LL_MAX_HEADER, klc_gfp_flag);
    if (! skb) {
        return NULL;
    }

    skb_reserve(skb, LL_MAX_HEADER);

    return skb;
}

static inline int klc_get_skb_info(struct sk_buff *skb, OUT KLC_SKB_INFO_S *info)
{
    static int (*get_skb_info_fn)(void *skb, void *info) = NULL;
    if (! get_skb_info_fn) {
        get_skb_info_fn = ulc_sys_get_sym("klc_get_skb_info");
        if (! get_skb_info_fn) {
            return -1;
        }
    }

    return get_skb_info_fn(skb, info);
}

static inline KLC_SKB_STRUCT_INFO_S * klc_get_skb_struct_info(void)
{
    static KLC_SKB_STRUCT_INFO_S info = {0};

    if (info.struct_size) {
        return &info;
    }

    int (*fn)(void *info) = ulc_sys_get_sym("klc_get_skb_struct_info");
    if (fn) {
        fn(&info);
    }

    if (info.struct_size == 0) {
        return NULL;
    }

    return &info;
}

/* 返回 skb->len, 报文总长度 */
static inline int klc_skb_len(struct sk_buff *skb)
{
    KLC_SKB_STRUCT_INFO_S *info = klc_get_skb_struct_info();
    if (! info) {
        return 0;
    }

    unsigned int *ptr = (void*)skb + info->len_off;

    return *ptr;
}

/* 返回 skb->data_len, 非线性区数据长度 */
static inline int klc_skb_data_len(struct sk_buff *skb)
{
    KLC_SKB_STRUCT_INFO_S *info = klc_get_skb_struct_info();
    if (! info) {
        return 0;
    }

    unsigned int *ptr = (void*)skb + info->data_len_off;

    return *ptr;
}

/* 返回线性区数据长度 */
static inline int klc_skb_head_len(struct sk_buff *skb)
{
    int len = klc_skb_len(skb);
    int data_len = klc_skb_data_len(skb);
    return len - data_len;
}

static inline void * klc_skb_data(struct sk_buff *skb)
{
    KLC_SKB_STRUCT_INFO_S *info = klc_get_skb_struct_info();
    if (! info) {
        return NULL;
    }

    void **ptr = (void*)skb + info->data_off;

    if (klc_is_sys32()) {
        return (void*)(long)(*(unsigned int*)ptr);
    } else {
        return *ptr;
    }
}

static inline void * skb_tail_pointer(struct sk_buff *skb)
{
    static void * (*skb_tail_pointer_fn)(void *) = NULL;
    if (!skb_tail_pointer_fn) {
        skb_tail_pointer_fn = ulc_sys_get_sym("skb_tail_pointer");
        if (! skb_tail_pointer_fn) {
            return NULL;
        }
    }

    return skb_tail_pointer_fn(skb);
}

static inline void klc_skb_set_dev(struct sk_buff *skb, void *dev /* struct net_device */)
{
    KLC_SKB_STRUCT_INFO_S *info = klc_get_skb_struct_info();
    if (! info) {
        return;
    }

    void **ptr = (void*)skb + info->dev_off;

    if (klc_is_sys32()) {
        *(int*)ptr = (int)(long)dev;
    } else {
        *ptr = dev;
    }
}

/* 获取skb->dev */
static inline void * klc_skb_dev(struct sk_buff *skb)
{
    KLC_SKB_STRUCT_INFO_S *info = klc_get_skb_struct_info();
    if (! info) {
        return NULL;
    }

    void **ptr = (void*)skb + info->dev_off;

    if (klc_is_sys32()) {
        long val = *(unsigned int*)ptr;
        return (void*)val;
    } else {
        return *ptr;
    }
}

/* 获取skb入接口, 如果是cpu则为0, 出错返回-1 */
static inline int klc_skb_iif(struct sk_buff *skb)
{
    KLC_SKB_STRUCT_INFO_S *info = klc_get_skb_struct_info();
    if (! info) {
        return -1;
    }

    int *ptr = (void*)skb + info->skb_iif_off;

    return *ptr;
}

static inline void klc_skb_set_protocol(struct sk_buff *skb, U16 protocol/* 网络序, 例如htons(ETH_P_IP) */)
{
    KLC_SKB_STRUCT_INFO_S *info = klc_get_skb_struct_info();
    if (! info) {
        return;
    }

    U16 *ptr = (void*)skb + info->protocol_off;
    *ptr = protocol;
}

static inline U16 klc_skb_protocol(struct sk_buff *skb)
{
    KLC_SKB_STRUCT_INFO_S *info = klc_get_skb_struct_info();
    if (! info) {
        return 0;
    }

    U16 *ptr = (void*)skb + info->protocol_off;
    return *ptr;
}

static inline int klc_skb_set_dst(struct sk_buff *skb, void *dst)
{
    KLC_SKB_STRUCT_INFO_S *info = klc_get_skb_struct_info();
    if ((! info) || (! info->dst_off)) {
        return -1;
    }

    if (klc_is_sys32()) {
        U32 *ptr = (void*)skb + info->dst_off;
        *ptr = (U32)(long)dst;
    } else {
        long *ptr = (void*)skb + info->dst_off;
        *ptr = (long)dst;
    }

    return 0;
}

static inline int klc_skb_add_users(struct sk_buff *skb, int val)
{
    KLC_SKB_STRUCT_INFO_S *info = klc_get_skb_struct_info();
    if (! info) {
        return -1;
    }

    void *ptr = (void*)skb + info->users_off;

    refcount_add(val, ptr);

    return 0;
}

static inline U8 klc_skb_get_ip_summed(struct sk_buff *skb)
{
    static U8 (*klc_skb_get_ip_summed_fn)(void *) = NULL;
    if (!klc_skb_get_ip_summed_fn) {
        klc_skb_get_ip_summed_fn = ulc_sys_get_sym("klc_skb_get_ip_summed");
        if (! klc_skb_get_ip_summed_fn) {
            return 0;
        }
    }

    return klc_skb_get_ip_summed_fn(skb);
}

static inline void klc_skb_set_ip_summed(struct sk_buff *skb, U8 ip_summed)
{
    static void * (*klc_skb_set_ip_summed_fn)(void *, U8) = NULL;
    if (!klc_skb_set_ip_summed_fn) {
        klc_skb_set_ip_summed_fn = ulc_sys_get_sym("klc_skb_set_ip_summed");
        if (! klc_skb_set_ip_summed_fn) {
            return;
        }
    }

    if (klc_is_sys32()) {
        U64 p1 = (U32)(long)skb; p1 |= (((U64)ip_summed) << 32);
        void (*klc_skb_set_ip_summed_fn32)(U64) = (void*)klc_skb_set_ip_summed_fn;
        return klc_skb_set_ip_summed_fn32(p1);
    } else {
        klc_skb_set_ip_summed_fn(skb, ip_summed);
    }
}

static inline U8 klc_skb_get_pkt_type(struct sk_buff *skb)
{
    static U8 (*klc_skb_get_pkt_type_fn)(void *) = NULL;
    if (!klc_skb_get_pkt_type_fn) {
        klc_skb_get_pkt_type_fn = ulc_sys_get_sym("klc_skb_get_pkt_type");
        if (! klc_skb_get_pkt_type_fn) {
            return 0;
        }
    }

    return klc_skb_get_pkt_type_fn(skb);
}

static inline void klc_skb_set_pkt_type(struct sk_buff *skb, U8 pkt_type)
{
    static void * (*klc_skb_set_pkt_type_fn)(void *, U8) = NULL;
    if (!klc_skb_set_pkt_type_fn) {
        klc_skb_set_pkt_type_fn = ulc_sys_get_sym("klc_skb_set_pkt_type");
        if (! klc_skb_set_pkt_type_fn) {
            return;
        }
    }

    if (klc_is_sys32()) {
        U64 p1 = (U32)(long)skb; p1 |= (((U64)pkt_type) << 32);
        void (*klc_skb_set_pkt_type_fn32)(U64) = (void*)klc_skb_set_pkt_type_fn;
        return klc_skb_set_pkt_type_fn32(p1);
    } else {
        klc_skb_set_pkt_type_fn(skb, pkt_type);
    }
}

static inline void kfree_skb(void *skb)
{
    static void (*free_skb_fn)(void *) = NULL;
    if (!free_skb_fn) {
        free_skb_fn = ulc_sys_get_sym("kfree_skb");
        if (! free_skb_fn ) {
            return;
        }
    }

    free_skb_fn(skb);
}

/* 将碎片区（frags）的数据“拉”进线性区 */
static inline BOOL_T pskb_may_pull(struct sk_buff *skb, unsigned int len)
{
    static BOOL_T (*pskb_may_pull_fn)(void *, unsigned int) = NULL;
    if (! pskb_may_pull_fn) {
        pskb_may_pull_fn = ulc_sys_get_sym("pskb_may_pull");
        if (! pskb_may_pull_fn) {
            return FALSE;
        }
    }

    if (klc_is_sys32()) {
        U64 p1 = (U32)(long)skb; p1 |= (((U64)len) << 32);
        BOOL_T (*pskb_may_pull_fn32)(U64) = (void*)pskb_may_pull_fn;
        return pskb_may_pull_fn32(p1);
    } else {
        return pskb_may_pull_fn(skb, len);
    }
}

/* 在 skb 尾部追加数据: 把 skb->tail 往后移动 len 字节, 把 skb->len 增加 len 字节 */
/* 返回增加的数据头部 */
static inline void * skb_put(struct sk_buff *skb, unsigned int len)
{
    static void * (*skb_put_fn)(void *, unsigned int) = NULL;
    if (! skb_put_fn) {
        skb_put_fn = ulc_sys_get_sym("skb_put");
        if (! skb_put_fn) {
            return NULL;
        }
    }

    if (klc_is_sys32()) {
        U64 p1 = (U32)(long)skb; p1 |= (((U64)len) << 32);
        void * (*skb_put_fn32)(U64) = (void*)skb_put_fn;
        return skb_put_fn32(p1);
    } else {
        return skb_put_fn(skb, len);
    }
}

/* skb_put并且清0, 尾部扩展可用数据区, skb->tail和skb->len同时增加len  */
static inline void * skb_put_zero(struct sk_buff *skb, unsigned int len)
{
    void *tmp = skb_put(skb, len);
    if (tmp) {
        memset(tmp, 0, len);
    }
    return tmp;
}

/* skb_put并且copy数据 */
static inline void *skb_put_data(struct sk_buff *skb, const void *data, unsigned int len)
{
	void *tmp = skb_put(skb, len);
    if (tmp) {
	    memcpy(tmp, data, len);
    }
	return tmp;
}

/* 砍掉头部len长度的数据 */
static inline void * skb_pull(struct sk_buff *skb, unsigned int len)
{
    static void * (*skb_pull_fn)(void *, unsigned int) = NULL;
    if (! skb_pull_fn) {
        skb_pull_fn = ulc_sys_get_sym("skb_pull");
        if (! skb_pull_fn) {
            return NULL;
        }
    }

    if (klc_is_sys32()) {
        U64 p1 = (U32)(long)skb; p1 |= (((U64)len) << 32);
        void * (*skb_pull_fn32)(U64) = (void*)skb_pull_fn;
        return skb_pull_fn32(p1);
    } else {
        return skb_pull_fn(skb, len);
    }
}

/* 在skb头部增加数据: skb->data -=len; skb->len += len */
static inline void * skb_push(struct sk_buff *skb, unsigned int len)
{
    static void * (*skb_push_fn)(struct sk_buff *skb, unsigned int len) = NULL;

    if (! skb_push_fn) {
        skb_push_fn = ulc_sys_get_sym("skb_push");
        if (! skb_push_fn) {
            return NULL;
        }
    }

    if (klc_is_sys32()) {
        U64 p1 = (U32)(long)skb; p1 |= (((U64)len) << 32);
        void * (*skb_push_fn32)(U64) = (void*)skb_push_fn;
        return skb_push_fn32(p1);
    } else {
        return skb_push_fn(skb, len);
    }
}

/* 将缓冲区长度缩减到指定的len，多余的尾部数据会被砍掉. 该函数要求 skb 必须是线性的 */
static inline void skb_trim(struct sk_buff *skb, unsigned int len)
{
    static void (*skb_trim_fn)(struct sk_buff *skb, unsigned int len) = NULL;

    if (! skb_trim_fn) {
        skb_trim_fn = ulc_sys_get_sym("skb_trim");
        if (! skb_trim_fn) {
            return;
        }
    }

    if (klc_is_sys32()) {
        U64 p1 = (U32)(long)skb; p1 |= (((U64)len) << 32);
        void (*skb_trim_fn32)(U64) = (void*)skb_trim_fn;
        skb_trim_fn32(p1);
    } else {
        skb_trim_fn(skb, len);
    }
}

/* 如果你的 skb 是非线性的（包含 frags 或 frag_list），或者你不确定它是否线性，应当使用 pskb_trim */
static inline int pskb_trim(struct sk_buff *skb, unsigned int len)
{
    static int (*pskb_trim_fn)(struct sk_buff *skb, unsigned int len) = NULL;

    if (! pskb_trim_fn) {
        pskb_trim_fn = ulc_sys_get_sym("pskb_trim");
        if (! pskb_trim_fn) {
            return -1;
        }
    }

    if (klc_is_sys32()) {
        U64 p1 = (U32)(long)skb; p1 |= (((U64)len) << 32);
        int (*pskb_trim_fn32)(U64) = (void*)pskb_trim_fn;
        return pskb_trim_fn32(p1);
    } else {
        return pskb_trim_fn(skb, len);
    }
}

/* 	将skb->network_header设置为skb->data相对于skb->head的偏移, 也就是默认当前的skb->data就是network_header */
static inline void skb_reset_network_header(struct sk_buff *skb)
{
    static void (*skb_reset_network_header_fn)(void *) = NULL;
    if (! skb_reset_network_header_fn) { 
        skb_reset_network_header_fn = ulc_sys_get_sym("skb_reset_network_header");
        if (! skb_reset_network_header_fn) {
            return;
        }
    }

    return skb_reset_network_header_fn(skb);
}

/* 	将skb->network_header设置为(skb->data + offset)相对于skb->head的偏移 */
static inline void skb_set_network_header(struct sk_buff *skb, const int offset)
{
    static void (*skb_set_network_header_fn)(void *, const int) = NULL;
    if (! skb_set_network_header_fn) { 
        skb_set_network_header_fn = ulc_sys_get_sym("skb_set_network_header");
        if (! skb_set_network_header_fn) {
            return;
        }
    }

    if (klc_is_sys32()) {
        U64 p1 = (U32)(long)skb; p1 |= (((U64)(U32)offset) << 32);
        void (*skb_set_network_header_fn32)(U64) = (void*)skb_set_network_header_fn;
        skb_set_network_header_fn32(p1);
    } else {
        skb_set_network_header_fn(skb, offset);
    }
}

/* 	将skb->transport_header设置为skb->data相对于skb->head的偏移, 也就是默认当前的skb->data就是transport_header*/
static inline void skb_reset_transport_header(struct sk_buff *skb)
{
    static void (*skb_reset_transport_header_fn)(void *) = NULL;
    if (! skb_reset_transport_header_fn) { 
        skb_reset_transport_header_fn = ulc_sys_get_sym("skb_reset_transport_header");
        if (! skb_reset_transport_header_fn) {
            return;
        }
    }

    return skb_reset_transport_header_fn(skb);
}

/* 将skb->transport_header设置为(skb->data + offset)相对于skb->head的偏移 */
static inline void skb_set_transport_header(struct sk_buff *skb, const int offset)
{
    static void (*skb_set_transport_header_fn)(void *, const int) = NULL;
    if (! skb_set_transport_header_fn) { 
        skb_set_transport_header_fn = ulc_sys_get_sym("skb_set_transport_header");
        if (! skb_set_transport_header_fn) {
            return;
        }
    }

    if (klc_is_sys32()) {
        U64 p1 = (U32)(long)skb; p1 |= (((U64)(U32)offset) << 32);
        void (*skb_set_transport_header_fn32)(U64) = (void*)skb_set_transport_header_fn;
        skb_set_transport_header_fn32(p1);
    } else {
        skb_set_transport_header_fn(skb, offset);
    }
}

/* 	将skb->mac_header设置为skb->data相对于skb->head的偏移, 也就是默认当前的skb->data就是mac_header*/
static inline void skb_reset_mac_header(struct sk_buff *skb)
{
    static void (*skb_reset_mac_header_fn)(void *) = NULL;
    if (! skb_reset_mac_header_fn) { 
        skb_reset_mac_header_fn = ulc_sys_get_sym("skb_reset_mac_header");
        if (! skb_reset_mac_header_fn) {
            return;
        }
    }

    return skb_reset_mac_header_fn(skb);
}

/* 将skb->mac_header设置为(skb->data + offset)相对于skb->head的偏移 */
static inline void skb_set_mac_header(struct sk_buff *skb, const int offset)
{
    static void (*skb_set_mac_header_fn)(void *, const int) = NULL;
    if (! skb_set_mac_header_fn) { 
        skb_set_mac_header_fn = ulc_sys_get_sym("skb_set_mac_header");
        if (! skb_set_mac_header_fn) {
            return;
        }
    }

    if (klc_is_sys32()) {
        U64 p1 = (U32)(long)skb; p1 |= (((U64)(U32)offset) << 32);
        void (*skb_set_mac_header_fn32)(U64) = (void*)skb_set_mac_header_fn;
        skb_set_mac_header_fn32(p1);
    } else {
        skb_set_mac_header_fn(skb, offset);
    }
}

/* 设置skb发送时使用网卡的哪个队列 */
static inline void skb_set_queue_mapping(struct sk_buff *skb, U16 queue_mapping)
{
    static void (*skb_set_queue_mapping_fn)(void *, U16) = NULL;
    if (! skb_set_queue_mapping_fn) { 
        skb_set_queue_mapping_fn = ulc_sys_get_sym("skb_set_queue_mapping");
        if (! skb_set_queue_mapping_fn) {
            return;
        }
    }

    if (klc_is_sys32()) {
        U64 p1 = (U32)(long)skb; p1 |= (((U64)queue_mapping) << 32);
        void (*skb_set_queue_mapping_fn32)(U64) = (void*)skb_set_queue_mapping_fn;
        skb_set_queue_mapping_fn32(p1);
    } else {
        skb_set_queue_mapping_fn(skb, queue_mapping);
    }
}

static inline struct sk_buff * skb_clone(struct sk_buff *skb, unsigned int gfp_flag)
{
    static void * (*skb_clone_fn)(void *, U16) = NULL;
    if (! skb_clone_fn) { 
        skb_clone_fn = ulc_sys_get_sym("skb_clone");
        if (! skb_clone_fn) {
            return NULL;
        }
    }

    if (klc_is_sys32()) {
        U64 p1 = (U32)(long)skb; p1 |= (((U64)gfp_flag) << 32);
        void * (*skb_clone_fn32)(U64) = (void*)skb_clone_fn;
        return skb_clone_fn32(p1);
    } else {
        return skb_clone_fn(skb, gfp_flag);
    }
}

static inline struct sk_buff * skb_copy(struct sk_buff *skb, unsigned int gfp_flag)
{
    static void * (*skb_copy_fn)(void *, U16) = NULL;
    if (! skb_copy_fn) { 
        skb_copy_fn = ulc_sys_get_sym("skb_copy");
        if (! skb_copy_fn) {
            return NULL;
        }
    }

    if (klc_is_sys32()) {
        U64 p1 = (U32)(long)skb; p1 |= (((U64)gfp_flag) << 32);
        void * (*skb_copy_fn32)(U64) = (void*)skb_copy_fn;
        return skb_copy_fn32(p1);
    } else {
        return skb_copy_fn(skb, gfp_flag);
    }
}

#ifdef __cplusplus
}
#endif
#endif //KLC_SYM_SKB_H_
