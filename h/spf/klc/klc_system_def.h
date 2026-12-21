/******************************************************************************
* Copyright (C), Xingang.Li
* Author: Xingang.Li  Version: 1.0
* Date: 2026-12-20
* Description: 
******************************************************************************/
#ifndef _KLC_SYSTEM_DEF_H_
#define _KLC_SYSTEM_DEF_H_

#ifdef __cplusplus
extern "C" {
#endif

struct sk_buff;
struct net_device; 
struct nf_hook_state;
struct netdev_queue;
struct net;
struct socket;
struct sock;
struct sockaddr;
struct msghdr;
struct iov_iter;
struct nf_conn; 
struct nf_nat_range2;

typedef struct flowi4{
    U8 data[80];
}KLC_FLOWI4_S;


#ifdef __cplusplus
}
#endif
#endif 
