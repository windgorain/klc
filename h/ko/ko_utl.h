/*================================================================
* Copyright (C), Xingang.Li
* Author:      Xingang.Li  Version: 1.0  Date: 2016-10-2
* Description: 
* History:     
================================================================*/
#ifndef _KO_UTL_H
#define _KO_UTL_H

#include "ko_errcode.h"

#ifdef __cplusplus
extern "C"
{
#endif

#define KO_ErrPrint(fmt, ...) printk_ratelimited(KERN_ERR fmt, ##__VA_ARGS__)
#define KO_InfoPrint(fmt, ...) printk_ratelimited(KERN_INFO fmt, ##__VA_ARGS__)

#define KO_PrintLn() KO_InfoPrint("Line: %d\n", __LINE__)

#define KO_Print(fmt, ...) KO_InfoPrint(fmt, ##__VA_ARGS__)

#ifdef setup_timer
#define KO_SETUP_TIMER setup_timer
#else
#define KO_SETUP_TIMER timer_setup
#endif

#ifdef __cplusplus
}
#endif
#endif 
