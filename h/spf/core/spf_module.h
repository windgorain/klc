/******************************************************************************
* Copyright (C), Xingang.Li
* Author:      Xingang.Li  Version: 1.0
* Description:
******************************************************************************/
#ifndef _SPF_MODULE_H_
#define _SPF_MODULE_H_

#include "utl/spf_ctl_def.h"
#include "spf/spf_string.h"

#ifdef __cplusplus
extern "C" {
#endif

extern SPF_MOD_INFO_S ___g_mod_info;



#define SPF_MODINFO_DEF(_ver, _must_enable) \
    SPF_MOD_INFO_S ___g_mod_info = {.ver = (_ver), \
        .compile_time = __DATE__ " "  __TIME__, \
        .enable = (_must_enable), \
        .must_enable = (_must_enable), \
    }

static inline int _spfmod_build_info(OUT SPF_IOCTL_S *d, SPF_MOD_INFO_S *info)
{
    int len = MIN((int)d->out_data_size, sizeof(*info));
    memcpy(d->out_data, info, len);
    return len;
}

static inline int _spfmod_enable(OUT SPF_IOCTL_S *d, SPF_MOD_INFO_S *info)
{
    if (info->must_enable) {
        info->enable = 1;
        return 0;
    }

    SPF_MOD_ENABLE_S *f = d->in_data;
    info->enable = f->enable;

    return 0;
}

static inline int _spfmod_set_self(OUT SPF_IOCTL_S *d, SPF_MOD_INFO_S *info)
{
    if (info->self) {
        return BS_ALREADY_EXIST;
    }

    info->self = d->in_data;

    return 0;
}

#define SPF_MOD_COMMON_CASE \
        case SPF_MOD_IOCTL_GET_MOD_INFO: return _spfmod_build_info(d, &___g_mod_info); \
        case SPF_MOD_IOCTL_ENABLE: return _spfmod_enable(d, &___g_mod_info); \
        case SPF_MOD_IOCTL_SET_SELF: return _spfmod_set_self(d, &___g_mod_info);

#define SPF_MOD_COMMON_DEF(_ver, _must_enable) \
    SPF_MODINFO_DEF(_ver, _must_enable); \
    SEC(SPF_SEC_MODULE_IOCTL) \
    int __dft_module_ioctl(SPF_IOCTL_S *d) { \
    switch (d->ioctl_cmd) { \
        SPF_MOD_COMMON_CASE \
    } \
    return 0; \
}


#define SPFMOD_IsEnable() (___g_mod_info.enable)
#define __g_spf_self (___g_mod_info.self)

#ifdef __cplusplus
}
#endif
#endif 
