/******************************************************************************
* Copyright (C), Xingang.Li
* Author:      Xingang.Li  Version: 1.0
* Description:
******************************************************************************/
#ifndef _SPF_HOOKPOINT_DEF_H_
#define _SPF_HOOKPOINT_DEF_H_

#ifdef __cplusplus
extern "C" {
#endif

enum {
    SPF_HP_CMD = 0,
    SPF_HP_XDP,
};

enum {
    SPF_HP_RET_CONTINUE = 0,
    SPF_HP_RET_STOP
};

#ifdef __cplusplus
}
#endif
#endif
