/*

AUTHOR : VIJAY KUMAR (5898)
DATE : 19 DEC 2024

*/



#ifndef UDM_NAMF_HANDLER_H
#define UDM_NAMF_HANDLER_H

#include "context.h"

#ifdef __cplusplus
extern "C" {
#endif

bool udm_nudm_mt_handle_ue_info_get(
    udm_ue_t *udm_ue, ogs_sbi_stream_t *stream, ogs_sbi_message_t *message);        

bool udm_nudm_mt_handle_provide_loc_info_get(udm_ue_t *udm_ue, ogs_sbi_stream_t *stream, ogs_sbi_message_t *message);  

bool udm_namf_mt_handle_ue_info(udm_ue_t *udm_ue, ogs_sbi_stream_t *stream, ogs_sbi_message_t *recvmsg);    

bool udm_namf_mt_handle_provide_loc_info(udm_ue_t *udm_ue, ogs_sbi_stream_t *stream, ogs_sbi_message_t *recvmsg);  


#ifdef __cplusplus
}
#endif

#endif /* UDM_NAMF_HANDLER_H */