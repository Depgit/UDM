/*

AUTHOR : VIJAY KUMAR (5898)
DATE : 19 DEC 2024

*/

#include "sbi-path.h"
#include "namf-handler.h"
#include "namf-build.h"


ogs_sbi_request_t *build_request_for_namf_mt_tads_info(udm_ue_t *udm_ue, void *data) {

    ogs_sbi_message_t sendmsg;
    ogs_sbi_request_t *request = NULL;
    ogs_sbi_message_t *recvmsg = NULL;
    recvmsg = data;
    ogs_assert(recvmsg);
    ogs_assert(udm_ue);

    memset(&sendmsg, 0, sizeof(sendmsg));
    sendmsg.h.method = (char *)OGS_SBI_HTTP_METHOD_GET;
    sendmsg.h.service.name = (char *)OGS_SBI_SERVICE_NAME_NAMF_MT;
    sendmsg.h.api.version = (char *)OGS_SBI_API_V1;
    sendmsg.h.resource.component[0] = udm_ue->supi;
  
    //sendmsg.h.resource.component[1] = OGS_SBI_RESOURCE_NAME_TADS;
    sendmsg.param.info_class = recvmsg->param.info_class;
    request = ogs_sbi_build_request(&sendmsg);
    if(!request){
        ogs_error("Failed to build response for [%s]", udm_ue->suci);   
        return false;
        ogs_assert(request);
    }
    //OpenAPI_ue_info_free(sendmsg.ue_info);
    return request;
}

ogs_sbi_request_t *build_request_for_namf_mt_user_state(udm_ue_t *udm_ue, void *data){
    ogs_sbi_message_t message;
    ogs_sbi_request_t *request = NULL;

    ogs_assert(udm_ue);
     

    memset(&message, 0, sizeof(message));
    message.h.method = (char *)OGS_SBI_HTTP_METHOD_GET;
    message.h.service.name = (char *)OGS_SBI_SERVICE_NAME_NAMF_MT;
    message.h.api.version = (char *)OGS_SBI_API_V1;
    // message.h.resource.component[0] =
    //    (char *)OGS_SBI_RESOURCE_NAME_INFO_CLASS_TADS;
    message.h.resource.component[0] = udm_ue->suci;
    message.h.resource.component[1] = (char *)OGS_SBI_RESOURCE_NAME_USER_STATE;
    
    request = ogs_sbi_build_request(&message);
    if(!request){
        ogs_error("Failed to build response for [%s]", udm_ue->suci);   
        return false;
        ogs_assert(request);
    }
    //OpenAPI_ue_info_free(sendmsg.ue_info);
    return request;
}

ogs_sbi_request_t *build_request_for_namf_mt_5g_Srvcc_Info(udm_ue_t *udm_ue, void *data){
    ogs_sbi_message_t message;
    ogs_sbi_request_t *request = NULL;

    ogs_assert(udm_ue);
     

    memset(&message, 0, sizeof(message));
    message.h.method = (char *)OGS_SBI_HTTP_METHOD_GET;
    message.h.service.name = (char *)OGS_SBI_SERVICE_NAME_NAMF_MT;
    message.h.api.version = (char *)OGS_SBI_API_V1;
    // message.h.resource.component[0] =
    //    (char *)OGS_SBI_RESOURCE_NAME_INFO_CLASS_TADS;
    message.h.resource.component[0] = udm_ue->suci;
    message.h.resource.component[1] = (char *)OGS_SBI_RESOURCE_NAME_5G_SRVCC_INFO;
    
    request = ogs_sbi_build_request(&message);
    if(!request){
        ogs_error("Failed to build response for [%s]", udm_ue->suci);   
        return false;
        ogs_assert(request);
    }
    //OpenAPI_ue_info_free(sendmsg.ue_info);
    return request;
}



ogs_sbi_request_t* build_request_for_namf_mt_provide_loc_info(
    udm_ue_t *udm_ue, void *data)
{

    ogs_sbi_message_t message;
    ogs_sbi_message_t *recvmsg = NULL;
    ogs_sbi_request_t *request = NULL;
    //OpenAPI_rat_type_e rat_type = 1;
    ogs_assert(udm_ue);
    
    recvmsg = data;
    ogs_assert(recvmsg);
    
    memset(&message, 0, sizeof(message));
    message.h.method = (char *)OGS_SBI_HTTP_METHOD_POST;
    message.h.service.name = (char *)OGS_SBI_SERVICE_NAME_NAMF_LOC;
    message.h.api.version = (char *)OGS_SBI_API_V1;
    message.h.resource.component[0] = udm_ue->supi;
    message.h.resource.component[1] = (char *)OGS_SBI_RESOURCE_NAME_PROVIDE_LOCATION_INFO;

    // message.LocationInfoRequest = ogs_malloc(sizeof(OpenAPI_location_info_request_t));
    // message.LocationInfoRequest->is_req5gs_loc = true;
    // message.LocationInfoRequest->is_req_current_loc = true;
    // message.LocationInfoRequest->is_req_rat_type = rat_type;
    // message.LocationInfoRequest->is_req_time_zone = "";
    // message.LocationInfoRequest->supported_features = "1234";

   
    message.LocationInfoRequest = ogs_malloc(sizeof(OpenAPI_location_info_request_t));

    message.LocationInfoRequest->is_req5gs_loc = recvmsg->LocationInfoRequest->is_req5gs_loc;
    message.LocationInfoRequest->is_req_current_loc = recvmsg->LocationInfoRequest->is_req_current_loc;
    message.LocationInfoRequest->is_req_rat_type = recvmsg->LocationInfoRequest->is_req_rat_type;
    message.LocationInfoRequest->is_req_time_zone = recvmsg->LocationInfoRequest->is_req_time_zone;
    if(recvmsg->LocationInfoRequest->supported_features){
        message.LocationInfoRequest->supported_features = recvmsg->LocationInfoRequest->supported_features;
    }
    

    request = ogs_sbi_build_request(&message);
   
    if(!request){
        ogs_error("Failed to build response for [%s]", udm_ue->suci);   
        //return false;
        ogs_assert(request);

    }
    //OpenAPI_location_info_request_free(message.LocationInfoRequest);
    return request;
}