/******************************************************************************
* Copyright (C), Xingang.Li
* Author: Xingang.Li  Version: 1.0
* Date: 2026-12-11
* Description: 
******************************************************************************/
#ifndef _SPF_SYS_NF_DEF_H_
#define _SPF_SYS_NF_DEF_H_

#ifdef __cplusplus
extern "C" {
#endif

#ifndef NF_DROP 
#define NF_DROP 0
#define NF_ACCEPT 1
#define NF_STOLEN 2
#define NF_QUEUE 3
#define NF_REPEAT 4
#define NF_STOP 5	
#define NF_MAX_VERDICT NF_STOP
#endif

struct nf_hook_state;
struct sk_buff;

typedef struct {
    const struct nf_hook_state *state;
    struct sk_buff *skb;
}SPF_NF_S;

#ifdef __cplusplus
}
#endif
#endif 
