/******************************************************************************
* Copyright (C), Xingang.Li
* Author: Xingang.Li  Version: 1.0
* Date: 2026-12-11
* Description: 
******************************************************************************/
#ifndef _SPF_SYS_XDP_DEF_H_
#define _SPF_SYS_XDP_DEF_H_

#ifdef __cplusplus
extern "C" {
#endif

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
	SPF_XDP_ABORTED = 0,
	SPF_XDP_DROP,
	SPF_XDP_PASS,
	SPF_XDP_TX,       
	SPF_XDP_REDIRECT, 
};



#ifdef __cplusplus
}
#endif
#endif 
