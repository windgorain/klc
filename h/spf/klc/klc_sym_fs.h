/******************************************************************************
* Copyright (C), Xingang.Li
* Author: Xingang.Li  Version: 1.0
* Date: 2026-11-03
* Description: 
******************************************************************************/
#ifndef _KLC_SYM_FS_H_
#define _KLC_SYM_FS_H_

#ifdef __cplusplus
extern "C" {
#endif

static inline int kernel_read_file_from_path(const char *path, void **buf, U64 *file_size, U64 buf_size, int id)
{
    static int (*kernel_read_file_from_path_fn)(const void*, void**, void*,U64,int) = NULL;
    if (! kernel_read_file_from_path_fn) { 
        kernel_read_file_from_path_fn = ulc_sys_get_sym("klc_kernel_read_file_from_path");
        if (! kernel_read_file_from_path_fn) {
            return -1;
        }
    }

    return kernel_read_file_from_path_fn(path, buf, file_size, buf_size, id);
}

#ifdef __cplusplus
}
#endif
#endif 
