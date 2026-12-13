/******************************************************************************
* Copyright (C), Xingang.Li
* Author:      Xingang.Li  Version: 1.0
* Description:
******************************************************************************/
#ifndef _SPF_LOADER_H_
#define _SPF_LOADER_H_

#include "spf_def.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    int type;
    int reserved;
    SPF_PARAM_S *param __attribute__((aligned(8)));
}SPF_RUN_HOOKPOINT_S;

typedef struct {
    void (*finit)(void) __attribute__((aligned(8)));
    long (*spf_ctl)(int cmd, void *data) __attribute__((aligned(8)));
    int (*spf_sctl)(char *in, int in_len, OUT void *out, int out_size) __attribute__((aligned(8)));
}SPF_LOADER_S;

#ifdef __cplusplus
}
#endif
#endif
