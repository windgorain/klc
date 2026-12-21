/******************************************************************************
* Copyright (C), Xingang.Li
* Author: Xingang.Li  Version: 1.0
* Date: 2026-12-20
* Description: 
******************************************************************************/
#ifndef _KLC_SYSTEM_ID_H_
#define _KLC_SYSTEM_ID_H_

#include "utl/spf_def.h"

#ifdef __cplusplus
extern "C" {
#endif

#define KLC_SYSTEM_ID_IS_SYS32              (SPF_IDFUNC_SYSTEM | 0)
#define KLC_SYSTEM_ID_KFREE_SKB             (SPF_IDFUNC_SYSTEM | 1)
#define KLC_SYSTEM_ID_INIT_NETDEV           (SPF_IDFUNC_SYSTEM | 2)
#define KLC_SYSTEM_ID_REGISTER_NETDEV       (SPF_IDFUNC_SYSTEM | 3)
#define KLC_SYSTEM_ID_UNREGISTER_NETDEV     (SPF_IDFUNC_SYSTEM | 4)
#define KLC_SYSTEM_ID_FREE_NETDEV           (SPF_IDFUNC_SYSTEM | 5)
#define KLC_SYSTEM_ID_NETIF_START_QUEUE     (SPF_IDFUNC_SYSTEM | 6)
#define KLC_SYSTEM_ID_NETIF_STOP_QUEUE      (SPF_IDFUNC_SYSTEM | 7)
#define KLC_SYSTEM_ID_ALLOC_ETHERDEV_MQS    (SPF_IDFUNC_SYSTEM | 8)
#define KLC_SYSTEM_ID_IP_ROUTE_OUTPUT_FLOW  (SPF_IDFUNC_SYSTEM | 9)
#define KLC_SYSTEM_ID_IP_LOCAL_OUT          (SPF_IDFUNC_SYSTEM | 10)
#define KLC_SYSTEM_ID_IP_LOCAL_ROUTE_OUT    (SPF_IDFUNC_SYSTEM | 11)

#ifdef __cplusplus
}
#endif
#endif 
