/******************************************************************************
* Copyright (C), Xingang.Li
* Author:      Xingang.Li  Version: 1.0
* Description:
******************************************************************************/
#ifndef _KLC_NL_DEF_H
#define _KLC_NL_DEF_H
#include "utl/spf_def.h"
#ifdef __cplusplus
extern "C"
{
#endif

typedef struct {
    U32 id;
    U64 value;
}KLC_KV_SET_NL_S;

typedef struct {
    U64 len;
    char data[0];
}KLC_LOAD_BARE_NL_S;

#define KLC_SPF_CMD_ARGC_MAX 16
typedef struct {
    char group_name[SPF_GROUP_NAME_SIZE];
    char instance[SPF_NAME_SIZE];
    U32 argc;
    char argv[KLC_SPF_CMD_ARGC_MAX][128];
}KLC_SPF_CMD_NL_S;

#ifdef __cplusplus
}
#endif
#endif 
