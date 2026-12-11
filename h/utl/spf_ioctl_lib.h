/******************************************************************************
* Copyright (C), Xingang.Li
* Author: Xingang.Li  Version: 1.0
* Description: 
******************************************************************************/
#ifndef _SPF_IOCTL_LIB_H_
#define _SPF_IOCTL_LIB_H_

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    IN void *in_data __attribute__((aligned(8)));   
    OUT void *out_data __attribute__((aligned(8))); 
    IN U32 in_data_len __attribute__((aligned(8))); 
    IN U32 out_data_size; 
}SPF_IOCTL_S;

#ifdef __cplusplus
}
#endif
#endif 
