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
#define SPF_NS_NAME_SIZE 32
#define SPF_FILENAME_SIZE 36  
#define SPF_LOADER_MAX_MAPS 32
#define SPF_LOADER_MAX_PROGS 32


#define SPF_IDFUNC_SYSTEM  0x00000000
#define SPF_IDFUNC_TEST    0x00010000
#define SPF_IDFUNC_USER    0x00020000

typedef struct {
    U64 p[5];    
    U64 bpf_ret; 
}SPF_PARAM_S;

typedef enum {
    ULC_FUNC_SCOPE_NS = 0,  
    ULC_FUNC_SCOPE_GLOBAL,  
    ULC_FUNC_SCOPE_AUTO,    
}SPF_FUNC_SCOPE_E;


typedef struct {
    U8 ns: 1;           
    U32 global_ver;     
    U32 ns_ver;         
    void *func;         
}SPF_FUNC_CACHE_S;

#ifdef __cplusplus
}
#endif
#endif 
