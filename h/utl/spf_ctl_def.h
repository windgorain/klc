/******************************************************************************
* Copyright (C), Xingang.Li
* Author: Xingang.Li  Version: 1.0
* Date: 2026-12-12
* Description: 
******************************************************************************/
#ifndef _SPF_CTL_DEF_H_
#define _SPF_CTL_DEF_H_

#ifdef __cplusplus
extern "C" {
#endif


enum {
    SPF_CTL_LOAD_INSTANCE = 0,  
    SPF_CTL_GET_NEXT_PROG,      
    SPF_CTL_RUN_HOOKPOINT,      
    SPF_CTL_RUN_HOOKPOINT_LOCK, 
    SPF_CTL_RUN_PROG,           
    SPF_CTL_RUN_BYTECODE,       
    SPF_CTL_RUN_ID_FUNC,        
    SPF_CTL_RUN_NAME_FUNC,      
    SPF_CTL_GET_NAME_FUNC,      
    SPF_CTL_EVOB_NOTIFY,        
    SPF_CTL_SET_AGENT,          
    SPF_CTL_IOCTL,              
};



enum {
    SPF_MOD_IOCTL_GET_MOD_INFO = 1000001,
    SPF_MOD_IOCTL_ENABLE,
    SPF_MOD_IOCTL_SET_SELF,  
};

enum {
    SPF_IOCTL_GET_INSTANCE = 0,     
    SPF_IOCTL_INSTANCE_EXIST,       
    SPF_IOCTL_GET_NAMEFUNC,         
    SPF_IOCTL_GET_IDFUNC,           
    SPF_IOCTL_GET_EVOB,             
    SPF_IOCTL_LIST_GW,              
    SPF_IOCTL_GET_GW,               
    SPF_IOCTL_ADD_GROUP,            
    SPF_IOCTL_DEL_GROUP,            
    SPF_IOCTL_ENABLE_GROUP,         
    SPF_IOCTL_LIST_GROUP,           
};

typedef struct {
    U32 ioctl_cmd;
    U32 in_data_len;     
    U32 out_data_size;   
    U32 reserved;
    IN void *in_data __attribute__((aligned(8)));   
    OUT void *out_data __attribute__((aligned(8))); 
}SPF_IOCTL_S;


#ifdef __cplusplus
}
#endif
#endif 
