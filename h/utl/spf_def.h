/******************************************************************
*   Created by LiXingang
*   Description: 
*
******************************************************************/
#ifndef _SPF_DEF_H
#define _SPF_DEF_H

#ifdef __cplusplus
extern "C"
{
#endif

#define SPF_NAME_SIZE 32
#define SPF_GROUP_NAME_SIZE 32
#define SPF_FILENAME_SIZE 36  
#define SPF_LOADER_MAX_MAPS 32
#define SPF_LOADER_MAX_PROGS 32

typedef struct {
    U64 p[5];    
    U64 bpf_ret; 
}SPF_PARAM_S;

#ifdef __cplusplus
}
#endif
#endif 
