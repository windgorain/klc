/******************************************************************************
* Copyright (C), Xingang.Li
* Author: Xingang.Li  Version: 1.0
* Date: 2026-12-18
* Description: 
******************************************************************************/
#ifndef _KLC_SYSTEM_H_
#define _KLC_SYSTEM_H_

#ifdef __cplusplus
extern "C" {
#endif

struct sk_buff;
struct net_device; 



static inline BOOL_T klc_is_sys32(void)
{
    return ulc_namefunc_run(FALSE, "system.klc_is_sys32");
}

static inline void kfree_skb(struct sk_buff *skb)
{
    ulc_namefunc_run(0, "system.kfree_skb", skb);
}

static inline int klc_init_netdev(struct net_device *dev, char *name, const KLC_NET_DEV_OPS_S *ops, OUT void *netdev_ops)
{
    return ulc_namefunc_run(-1, "system.klc_init_netdev", dev, name, ops, netdev_ops);
}

static inline int register_netdev(struct net_device *dev)
{
    return ulc_namefunc_run(-1, "system.register_netdev", dev);
}

static inline void unregister_netdev(struct net_device *dev)
{
    ulc_namefunc_run(0, "system.unregister_netdev", dev);
}

static inline void free_netdev(struct net_device *dev)
{
    ulc_namefunc_run(0, "system.free_netdev", dev);
}


static inline void netif_start_queue(struct net_device *dev)
{
    ulc_namefunc_run(0, "system.netif_start_queue", dev);
}


static inline void netif_stop_queue(struct net_device *dev)
{
    ulc_namefunc_run(0, "system.netif_stop_queue", dev);
}

static inline struct net_device * alloc_etherdev_mqs(int sizeof_priv, unsigned int txqs, unsigned int rxqs)
{
    return (void*)(long)ulc_namefunc_run(0, "system.alloc_etherdev_mqs", sizeof_priv, txqs, rxqs);
}

#ifdef __cplusplus
}
#endif
#endif 
