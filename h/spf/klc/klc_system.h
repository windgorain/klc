/******************************************************************************
* Copyright (C), Xingang.Li
* Author: Xingang.Li  Version: 1.0
* Date: 2026-12-18
* Description: 
******************************************************************************/
#ifndef _KLC_SYSTEM_H_
#define _KLC_SYSTEM_H_

#include "klc_system_def.h"
#include "klc_system_id.h"

#ifdef __cplusplus
extern "C" {
#endif



static inline BOOL_T klc_is_sys32(void)
{
    return ulc_idfunc_run(FALSE, KLC_SYSTEM_ID_IS_SYS32);
}

static inline void kfree_skb(struct sk_buff *skb)
{
    static SPF_FUNC_CACHE_S c = {0};
    ulc_idfunc_crun(&c, 0, KLC_SYSTEM_ID_KFREE_SKB, skb);
}

static inline int klc_init_netdev(struct net_device *dev, char *name, const KLC_NET_DEV_OPS_S *ops, OUT void *netdev_ops)
{
    return ulc_idfunc_run(-1, KLC_SYSTEM_ID_INIT_NETDEV, dev, name, ops, netdev_ops);
}

static inline int register_netdev(struct net_device *dev)
{
    return ulc_idfunc_run(-1, KLC_SYSTEM_ID_REGISTER_NETDEV, dev);
}

static inline void unregister_netdev(struct net_device *dev)
{
    ulc_idfunc_run(0, KLC_SYSTEM_ID_UNREGISTER_NETDEV, dev);
}

static inline void free_netdev(struct net_device *dev)
{
    ulc_idfunc_run(0, KLC_SYSTEM_ID_FREE_NETDEV, dev);
}


static inline void netif_start_queue(struct net_device *dev)
{
    ulc_idfunc_run(0, KLC_SYSTEM_ID_NETIF_START_QUEUE, dev);
}


static inline void netif_stop_queue(struct net_device *dev)
{
    ulc_idfunc_run(0, KLC_SYSTEM_ID_NETIF_STOP_QUEUE, dev);
}

static inline struct net_device * alloc_etherdev_mqs(int sizeof_priv, unsigned int txqs, unsigned int rxqs)
{
    return (void*)(long)ulc_idfunc_run(0, KLC_SYSTEM_ID_ALLOC_ETHERDEV_MQS, sizeof_priv, txqs, rxqs);
}

static inline void * _khelper_ip_route_output_flow(struct net *net, struct flowi4 *flp4, const struct sock *sk)
{
    static SPF_FUNC_CACHE_S c = {0};
    return (void*)(long)ulc_idfunc_crun(&c, 0, KLC_SYSTEM_ID_IP_ROUTE_OUTPUT_FLOW, net, flp4, sk);
}

static inline void _khelper_ip_local_out(struct net *net, struct sock *sk, struct sk_buff *skb)
{
    static SPF_FUNC_CACHE_S c = {0};
    ulc_idfunc_crun(&c, 0, KLC_SYSTEM_ID_IP_LOCAL_OUT, net, sk, skb);
}

static inline void _khelper_ip_local_route_out(struct net *net, struct sock *sk, struct sk_buff *skb)
{
    static SPF_FUNC_CACHE_S c = {0};
    ulc_idfunc_crun(&c, 0, KLC_SYSTEM_ID_IP_LOCAL_ROUTE_OUT, net, sk, skb);
}

#ifdef __cplusplus
}
#endif
#endif 
