/******************************************************************************
* Copyright (C), Xingang.Li
* Author:      Xingang.Li  Version: 1.0
* Description:
******************************************************************************/
#ifndef _SPF_MODULE_H_
#define _SPF_MODULE_H_

#include "utl/mybpf_ioctl_def.h"
#include "spf/spf_string.h"

#ifdef __cplusplus
extern "C" {
#endif

/* SPF MOD的一些通用ioctl实现 */

#define SPF_MODINFO_DEF(_ver, _must_enable) \
    static SPF_MOD_INFO_S _g_mod_info = {.ver = (_ver), \
        .compile_time = __DATE__ " "  __TIME__, \
        .enable = (_must_enable), \
        .must_enable = (_must_enable), \
    }

static inline int _spfmod_build_info(OUT MYBPF_IOCTL_S *d, SPF_MOD_INFO_S *info)
{
    int len = MIN((int)d->out_data_size, sizeof(*info));
    memcpy(d->out_data, info, len);
    return len;
}

static inline int _spfmod_enable(OUT MYBPF_IOCTL_S *d, SPF_MOD_INFO_S *info)
{
    if (info->must_enable) {
        info->enable = 1;
        return 0;
    }

    SPF_MOD_ENABLE_S *f = d->in_data;
    info->enable = f->enable;

    return 0;
}

#define SPF_MOD_COMMON_CASE \
        case SPF_MOD_IOCTL_GET_MOD_INFO: \
            return _spfmod_build_info(d, &_g_mod_info); \
        case SPF_MOD_IOCTL_ENABLE: \
            return _spfmod_enable(d, &_g_mod_info);

#define SPF_MOD_COMMON_DEF(_ver, _must_enable) \
    SPF_MODINFO_DEF(_ver, _must_enable); \
    SEC(SPF_SEC_MODULE_IOCTL) \
    int __dft_module_ioctl(int cmd, MYBPF_IOCTL_S *d) { \
    switch (cmd) { \
        SPF_MOD_COMMON_CASE \
    } \
    return 0; \
}

/* 判断instance是否已经使能 */
#define SPFMOD_IsEnable() (_g_mod_info.enable)

#ifdef __cplusplus
}
#endif
#endif //SPF_MODULE_H_
