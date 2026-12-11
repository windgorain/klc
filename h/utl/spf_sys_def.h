/******************************************************************************
* Copyright (C), Xingang.Li
* Author:      Xingang.Li  Version: 1.0
* Description:
******************************************************************************/
#ifndef _SPF_SYS_DEF_H_
#define _SPF_SYS_DEF_H_

#ifdef __cplusplus
extern "C" {
#endif

#if 1 
    #ifndef TC_ACT_OK
    #define TC_ACT_UNSPEC	(-1)
    #define TC_ACT_OK		0
    #define TC_ACT_RECLASSIFY	1
    #define TC_ACT_SHOT		2
    #define TC_ACT_PIPE		3
    #define TC_ACT_STOLEN		4
    #define TC_ACT_QUEUED		5
    #define TC_ACT_REPEAT		6
    #define TC_ACT_REDIRECT		7
    #define TC_ACT_TRAP		8
    #endif
    
    typedef struct {
        void *data;
        void *data_end;
        void *data_meta;
    }SPF_TC_S;
#endif

#if 1 
    #ifndef XDP_FLAGS_SKB_MODE
    #define XDP_FLAGS_UPDATE_IF_NOEXIST	(1U << 0)
    #define XDP_FLAGS_SKB_MODE		(1U << 1)
    #define XDP_FLAGS_DRV_MODE		(1U << 2)
    #define XDP_FLAGS_HW_MODE		(1U << 3)
    #define XDP_FLAGS_REPLACE		(1U << 4)
    #define XDP_FLAGS_MODES			(XDP_FLAGS_SKB_MODE | XDP_FLAGS_DRV_MODE | XDP_FLAGS_HW_MODE)
    
    
    typedef struct xdp_buff {
    	void *data;     
    	void *data_end; 
    	void *data_meta;
    	
        
    	unsigned int ingress_ifindex; 
    	unsigned int rx_queue_index;  
    }SPF_XDP_BUFF_S;

    #endif

    typedef struct xdp_buff SPF_XDP_BUFF_S;
    
    
    enum {
    	MYBPF_XDP_ABORTED = 0,
    	MYBPF_XDP_DROP,
    	MYBPF_XDP_PASS,
    	MYBPF_XDP_TX,       
    	MYBPF_XDP_REDIRECT, 
    };
#endif

#if 1 
typedef struct {
    const struct nf_hook_state *state;
    struct sk_buff *skb;
}MYBPF_NF_S;
#endif
#ifdef __cplusplus
}
#endif
#endif
