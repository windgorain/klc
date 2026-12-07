/******************************************************************************
* Copyright (C), Xingang.Li
* Author:      Xingang.Li  Version: 1.0
* Description:
******************************************************************************/
#ifndef _MYBPF_SPF_SEC_H_
#define _MYBPF_SPF_SEC_H_

#include "spf/spf_evob_ev.h"

#ifdef __cplusplus
extern "C" {
#endif

#define SPF_SEC_EVENT ".spf.event"
#define SPF_SEC_CMD_PX ".spf.cmd/" /* prefix */
#define SPF_SEC_DATA_INIT ".spf.data.init"
#define SPF_SEC_NAMEFUNC_PX ".spf.namefunc/"
#define SPF_SEC_IDFUNC_PX ".spf.idfunc/"
#define SPF_SEC_EVOB_PX ".spf.evob/"
#define SPF_SEC_GWFN ".spf.gwfn"

#define SPF_SEC_DEPENDS ".spf.depends"
#define SPF_SEC_GWINFO ".spf.gwinfo"

/* ebpf map
   此类型的map在使用klctool加载到内核时,会预创建epbf map, 然后在load spf时传入进去. 而不是由spf loader创建内置map
*/
#define SPF_SEC_BPF_MAPS "maps"
#define SPF_MAPS_PATH "/sys/fs/bpf/klc/maps/"
#define BPF_MAPS_PATH "/sys/fs/bpf/"

/* mybpf 内置map, 由spf loader创建
1. 此类型map不会加载到ebpf系统
2. 增强可读性, 只要是用.spf.maps定义的map,立即知道是mybpf使用的
*/
#define SPF_SEC_MAP ".spf.maps" 

#define SPF_SEC_MODULE_IOCTL ".spf.module_ioctl"

#define SPF_EVOB_PRI_HIGH   1000000
#define SPF_EVOB_PRI_NORMAL 2000000
#define SPF_EVOB_PRI_LOW    3000000

#define _SEC_EVOB(_event, _pri) SEC(SPF_SEC_EVOB_PX #_event "/" #_pri)
#define SEC_EVOB(_event, _pri) _SEC_EVOB(_event, _pri) /* 如果_event本身是个宏定义的话,需要进行二次转换为数字 */

#define _SEC_ID_FUNC(_id) SEC(SPF_SEC_IDFUNC_PX #_id)
#define SEC_ID_FUNC(_id) _SEC_ID_FUNC(_id) /* 如果_id本身是个宏定义的话,需要进行二次转换为数字 */

#define _SEC_NAME_FUNC(_name) SEC(SPF_SEC_NAMEFUNC_PX _name)
#define SEC_NAME_FUNC(_name) _SEC_NAME_FUNC(_name)

enum {
    SPF_EVENT_SET_SELF = 0, /* 设置self指针. 返回值<0表示失败 */
    SPF_EVENT_INIT, /* 初始化,在加载namefunc/idfunc/evob等之前, 但已经加载了namemap. 返回值<0表示失败 */
    SPF_EVENT_AUTORUN,  /* 在加载namefunc/idfunc/evob等之后. 返回值被忽略 */
    SPF_EVENT_MODULE_QUIT, /* 通知所有module, 某个module要退出了. 返回值被忽略 */
    SPF_EVENT_FIN1, /* 通知完QUIT EVENT后立即通知FIN1 EVENT. 返回值被忽略 */
    SPF_EVENT_FIN2  /* deteach prog/namefunc/idfunc/evob之后. 返回值被忽略 */
};

/* 1000000以下为mod自定义 */
/* 通用module ioctl cmds. 1000000 以上 */
#define SPF_MOD_IOCTL_GET_MOD_INFO 1000001
#define SPF_MOD_IOCTL_ENABLE 1000002

/* enable/disable module */
typedef struct {
    U32 enable: 1;
}SPF_MOD_ENABLE_S;

/* module信息 */
typedef struct {
    U32 ver;
    char compile_time[32];
    U32 enable: 1; /* 当前状态是否enable */
    U32 must_enable: 1; /* 本模块是否必须enable的, 无法被关闭 */
}SPF_MOD_INFO_S;

typedef struct {
    U32 event;
    U32 stop: 1; /* ob设置此比较后,停止执行接下来的evob */
}SPF_EVOB_CTX_S;

typedef enum {
    SPF_GW_TYPE_NONE = 0, /* 无效type */
    SPF_GW_TYPE_ANY,
    SPF_GW_TYPE_XDP,    /* XDP, 参数为:MYBPF_XDP_BUFF_S*/
    SPF_GW_TYPE_TC,     /* TC, 参数为:MYBPF_TC_S */
    SPF_GW_TYPE_IS,     /* 判断数据是否是xxx. 比如判断SIP是否是中国IP, 返回TRUE/FALSE. 参数为:LDATA_S */

    SPF_GW_TYPE_MAX
}SPF_GW_TYPE_E;

typedef enum {
    SPF_GW_CLASS_NONE = 0,  /* 无效CLASS */
    SPF_GW_CLASS_ROOT,
    SPF_GW_CLASS_LEAF,
    SPF_GW_CLASS_PIPE,
    SPF_GW_CLASS_TRAFFIC,
    SPF_GW_CLASS_CLUSTER,
    SPF_GW_CLASS_ADAPTER,

    SPF_GW_CLASS_MAX,
}SPF_GW_CLASS_E;

typedef struct {
    U8 gw_class;      /* GW分类, SPF_GW_CLASS_E */
    U8 gw_in_type;    /* 只有type匹配才能互相连接. SPF_GW_TYPE_E */
    U8 gw_out_type;
    U32 max_slot;     /* 本GW最多支持多少槽位 */
}SPF_GW_INFO_S;

#define SPF_GW_DEF(_class, _in_type, _out_type, _slots) \
static SPF_GW_INFO_S SEC(SPF_SEC_GWINFO) g_gw_info = { \
    .gw_class = _class, \
    .gw_in_type = _in_type, \
    .gw_out_type = _out_type, \
    .max_slot = _slots, \
}

enum {
    SPF_SELF_IOCTL_ROOT_SGW_IN = 0, /* Root SGW接收到了事件, data: NULL */
};

#ifdef __cplusplus
}
#endif
#endif //MYBPF_SPF_SEC_H_
