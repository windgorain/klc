/******************************************************************************
* Copyright (C), Xingang.Li
* Author:      Xingang.Li  Version: 1.0
* Description:
******************************************************************************/
#ifndef _KLCKO_BARE_H
#define _KLCKO_BARE_H

#include "utl/spf_bare_def.h"

#ifdef __cplusplus
extern "C"
{
#endif

int KLC_LoadBare(void *data, int len, const void **tmp_helpers, OUT SPF_BARE_S *bare);
U64 KLC_RunBareMain(SPF_BARE_S *bare, SPF_PARAM_S *p);
void KLC_UnloadBare(SPF_BARE_S *bare);

#ifdef __cplusplus
}
#endif
#endif 
