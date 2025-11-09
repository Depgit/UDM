/*

AUTHOR : VIJAY KUMAR (5898)
DATE : 19 DEC 2024

*/


#ifndef UDM_NAMF_BUILD_H
#define UDM_NAMF_BUILD_H

#include "context.h"

#ifdef __cplusplus
extern "C" {
#endif

ogs_sbi_request_t *build_request_for_namf_mt_ue_info(udm_ue_t *udm_ue, void *data);      
ogs_sbi_request_t* build_request_for_namf_mt_provide_loc_info(udm_ue_t *udm_ue, void *data);    
ogs_sbi_request_t *build_request_for_namf_mt_5g_Srvcc_Info(udm_ue_t *udm_ue, void *data);              
ogs_sbi_request_t *build_request_for_namf_mt_user_state(udm_ue_t *udm_ue, void *data);                  
ogs_sbi_request_t *build_request_for_namf_mt_tads_info(udm_ue_t *udm_ue, void *data);                   


#ifdef __cplusplus
}
#endif

#endif /* UDM_NAMF_BUILD_H */