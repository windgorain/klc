/******************************************************************************
* Copyright (C), Xingang.Li
* Author: Xingang.Li  Version: 1.0
* Date: 2026-12-20
* Description: 
******************************************************************************/
#ifndef _KLCKO_OSCOMP_MOD_H_
#define _KLCKO_OSCOMP_MOD_H_

#ifdef __cplusplus
extern "C" {
#endif

int KlcKoInline_Init(void);
int KlcKoInline_InitSkb(void);
int KlcKoInline_InitNetdev(void);
int KlcKoInline_InitBottomHalf(void);
int KlcKoInline_InitRefcount(void);

#ifdef __cplusplus
}
#endif
#endif 
