/******************************************************************************
* Copyright (C), Xingang.Li
* Author:      Xingang.Li  Version: 1.0
* Description:
******************************************************************************/
#ifndef _SPF_SEC_DEF_H_
#define _SPF_SEC_DEF_H_

#include "utl/spf_def.h"
#include "spf/spf_evob_ev.h"

#ifdef __cplusplus
extern "C" {
#endif

#define SPF_SEC_EVENT ".spf.event"
#define SPF_SEC_CMD_MAIN ".spf.cmd.main"
#define SPF_SEC_DATA_INIT ".spf.data.init"
#define SPF_SEC_GROUP_NAMEFUNC_PX ".spf.gnamefunc/"
#define SPF_SEC_GROUP_IDFUNC_PX ".spf.gidfunc/"
#define SPF_SEC_GROUP_EVOB_PX ".spf.gevob/"
#define SPF_SEC_GLOBAL_NAMEFUNC_PX ".spf.namefunc/"
#define SPF_SEC_GLOBAL_IDFUNC_PX ".spf.idfunc/"
#define SPF_SEC_GLOBAL_EVOB_PX ".spf.evob/"
#define SPF_SEC_GWFN ".spf.gwfn"

#define SPF_SEC_DEPENDS ".spf.depends"
#define SPF_SEC_GWINFO ".spf.gwinfo"


#define SPF_SEC_BPF_MAPS "maps"
#define SPF_MAPS_PATH "/sys/fs/bpf/klc/maps/"
#define BPF_MAPS_PATH "/sys/fs/bpf/"


#define SPF_SEC_MAP ".spf.maps" 

#define SPF_SEC_MODULE_IOCTL ".spf.module_ioctl"

#define SPF_EVOB_PRI_HIGH   1000000
#define SPF_EVOB_PRI_NORMAL 2000000
#define SPF_EVOB_PRI_LOW    3000000

#define _SEC_GLOBAL_EVOB(_event, _pri) SEC(SPF_SEC_GLOBAL_EVOB_PX #_event "/" #_pri)
#define SEC_GLOBAL_EVOB(_event, _pri) _SEC_GLOBAL_EVOB(_event, _pri) 
#define SEC_EVOB(_event, _pri) SEC_GLOBAL_EVOB(_event, _pri)

#define _SEC_GROUP_EVOB(_event, _pri) SEC(SPF_SEC_GROUP_EVOB_PX #_event "/" #_pri)
#define SEC_GROUP_EVOB(_event, _pri) _SEC_GROUP_EVOB(_event, _pri) 

#define _SEC_GLOBAL_ID_FUNC(_id) SEC(SPF_SEC_GLOBAL_IDFUNC_PX #_id)
#define SEC_GLOBAL_ID_FUNC(_id) _SEC_GLOBAL_ID_FUNC(_id) 
#define SEC_ID_FUNC(_id) SEC_GLOBAL_ID_FUNC(_id) 

#define _SEC_GROUP_ID_FUNC(_id) SEC(SPF_SEC_GROUP_IDFUNC_PX #_id)
#define SEC_GROUP_ID_FUNC(_id) _SEC_GROUP_ID_FUNC(_id)

#define _SEC_GLOBAL_NAME_FUNC(_name) SEC(SPF_SEC_GLOBAL_NAMEFUNC_PX _name)
#define SEC_GLOBAL_NAME_FUNC(_name) _SEC_GLOBAL_NAME_FUNC(_name)
#define SEC_NAME_FUNC(_name) SEC_GLOBAL_NAME_FUNC(_name) 

#define _SEC_GROUP_NAME_FUNC(_name) SEC(SPF_SEC_GROUP_NAMEFUNC_PX _name)
#define SEC_GROUP_NAME_FUNC(_name) _SEC_GROUP_NAME_FUNC(_name)

enum {
    SPF_EVENT_INVALID = 0, 
    SPF_EVENT_INIT, 
    SPF_EVENT_AUTORUN,  
    SPF_EVENT_MODULE_QUIT, 
    SPF_EVENT_FIN1, 
    SPF_EVENT_FIN2  
};


typedef struct {
    char group_name[SPF_GROUP_NAME_SIZE]; 
    U32 enable: 1;
}SPF_MOD_ENABLE_S;


typedef struct {
    U32 ver;
    char compile_time[32];
    U32 enable: 1; 
    U32 must_enable: 1; 
    void *self;  
}SPF_MOD_INFO_S;

typedef struct {
    U32 event;
    U32 stop: 1; 
}SPF_EVOB_CTX_S;

typedef enum {
    SPF_GW_TYPE_NONE = 0, 
    SPF_GW_TYPE_ANY,
    SPF_GW_TYPE_XDP,    
    SPF_GW_TYPE_TC,     
    SPF_GW_TYPE_DATA,   
    SPF_GW_TYPE_NF,     

    SPF_GW_TYPE_MAX
}SPF_GW_TYPE_E;

typedef enum {
    SPF_GW_CLASS_NONE = 0,  
    SPF_GW_CLASS_ROOT,
    SPF_GW_CLASS_LEAF,
    SPF_GW_CLASS_PIPE,
    SPF_GW_CLASS_TRAFFIC,
    SPF_GW_CLASS_CLUSTER,

    SPF_GW_CLASS_MAX,
}SPF_GW_CLASS_E;

typedef struct {
    U8 gw_class;      
    U8 gw_in_type;    
    U8 gw_out_type;
    U32 max_slot;     
}SPF_GW_INFO_S;

#define SPF_GW_DEF(_class, _in_type, _out_type, _slots) \
static SPF_GW_INFO_S SEC(SPF_SEC_GWINFO) g_gw_info = { \
    .gw_class = _class, \
    .gw_in_type = _in_type, \
    .gw_out_type = _out_type, \
    .max_slot = _slots, \
}

enum {
    SPF_SELF_IOCTL_ROOT_SGW_IN = 0, 
};

#ifdef __cplusplus
}
#endif
#endif
