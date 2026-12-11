/******************************************************************************
* Copyright (C), Xingang.Li
* Author:      Xingang.Li  Version: 1.0
* Description:
******************************************************************************/
#ifndef _SPF_LOADER_H_
#define _SPF_LOADER_H_

#include "spf_ioctl_lib.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    char *group_name  __attribute__((aligned(8))); 
    char *instance __attribute__((aligned(8))); 
    char *filename __attribute__((aligned(8))); 
    FILE_MEM_S *m __attribute__((aligned(8)));
    const void **tmp_helpers __attribute__((aligned(8)));
    int *maps_fds __attribute__((aligned(8)));
    int map_count __attribute__((aligned(8)));  
    U32 flag;
}SPF_LOADER_PARAM_S;


typedef struct {
    char *group_name __attribute__((aligned(8)));
    char *instance __attribute__((aligned(8)));
    char *sec __attribute__((aligned(8)));
    void *prog __attribute__((aligned(8)));
}SPF_PROG_ITOR_S;

typedef struct {
    U32  match_instance_prefix: 1; 
    char *group_name __attribute__((aligned(8)));
    char *instance __attribute__((aligned(8)));
}SPF_GROUP_INSTANCE_MATCH_S;

typedef struct {
    union {
        void *prog;         
        char *name;         
        int type;           
        U32 id;             
        U32 event;          
    }__attribute__((aligned(8)));
    void *prog_end __attribute__((aligned(8))); 
    SPF_PARAM_S *param __attribute__((aligned(8)));
    char *group_name __attribute__((aligned(8)));
}SPF_PROG_RUN_S;

typedef struct {
    int cmd;
    U32 match_prefix: 1; 
    char *group_name __attribute__((aligned(8)));
    char *instance __attribute__((aligned(8)));
    SPF_IOCTL_S *ioctl __attribute__((aligned(8)));
}SPF_PROG_IOCTL_S;

typedef struct {
    int (*finit)(void) __attribute__((aligned(8)));
    int (*config_by_file)(char *config_file) __attribute__((aligned(8)));
    int (*load_instance)(SPF_LOADER_PARAM_S *p) __attribute__((aligned(8)));
    int (*unload_instance)(SPF_GROUP_INSTANCE_MATCH_S *group_instance) __attribute__((aligned(8)));
    void (*unload_group_all_instance)(char *group_name) __attribute__((aligned(8)));
    void * (*get_next_prog)(SPF_PROG_ITOR_S *itor) __attribute__((aligned(8)));
    int (*run_prog)(SPF_PROG_RUN_S *r) __attribute__((aligned(8)));
    int (*run_hookpoint)(SPF_PROG_RUN_S *r) __attribute__((aligned(8)));
    int (*lock_run_hookpoint)(SPF_PROG_RUN_S *r) __attribute__((aligned(8)));
    int (*run_bytecode)(SPF_PROG_RUN_S *r) __attribute__((aligned(8)));
    int (*run_idfunc)(SPF_PROG_RUN_S *r) __attribute__((aligned(8)));
    int (*run_namefunc)(SPF_PROG_RUN_S *r) __attribute__((aligned(8)));
    void * (*get_namefunc)(char *group, char *name) __attribute__((aligned(8)));
    int (*evob_notify)(SPF_PROG_RUN_S *r) __attribute__((aligned(8)));
    void (*set_agent)(U64 id, void *func) __attribute__((aligned(8)));
    int (*loader_ioctl)(U64 cmd, SPF_IOCTL_S *d) __attribute__((aligned(8)));
    int (*module_ioctl)(SPF_PROG_IOCTL_S *d) __attribute__((aligned(8)));
    int (*attach_gw)(char *group_name, char *sub_gw, char *to_gw, U32 slot) __attribute__((aligned(8)));
    int (*detach_gw)(char *group_name, char *from_gw, U32 slot) __attribute__((aligned(8)));
}SPF_LOADER_S;

#ifdef __cplusplus
}
#endif
#endif
