/*

AUTHOR : VIJAY KUMAR (5898)
DATE : 19 DEC 2024

*/





#include "namf-handler.h"
#include "namf-build.h"
#include "sbi-path.h"

// ........................... get nudm_mt ue_ifo and provide_loc_info start ..........................//

bool udm_nudm_mt_handle_ue_info_get(
    udm_ue_t *udm_ue, ogs_sbi_stream_t *stream, ogs_sbi_message_t *message)
{
   
    ogs_assert(udm_ue);
    ogs_assert(stream);
    ogs_assert(message);
    int r ;
    OpenAPI_ue_info_t *ue_info;
   

    SWITCH(message->param.info_class)
        CASE(OGS_SBI_RESOURCE_NAME_TADS)
            if (!stream) {
                ogs_error("Stream is NULL before calling udm_ue_sbi_discover_and_send");
                return false;
            }

            r = udm_ue_sbi_discover_and_send(OGS_SBI_SERVICE_TYPE_NAMF_MT, NULL, build_request_for_namf_mt_tads_info, udm_ue, stream,UDM_SBI_NO_STATE, message);
           
            ogs_expect(r == OGS_OK);
            ogs_assert(r != OGS_ERROR);
            break;  
        
        CASE(OGS_SBI_RESOURCE_NAME_USER_STATE)
            if (!stream) {
                ogs_error("Stream is NULL before calling udm_ue_sbi_discover_and_send");
                return false;
            }

            r = udm_ue_sbi_discover_and_send(OGS_SBI_SERVICE_TYPE_NAMF_MT, NULL, build_request_for_namf_mt_user_state, udm_ue, stream,UDM_SBI_NO_STATE, message);
           
            ogs_expect(r == OGS_OK);
            ogs_assert(r != OGS_ERROR);
            break;

        CASE(OGS_SBI_RESOURCE_NAME_5G_SRVCC_INFO)
            if (!stream) {
                ogs_error("Stream is NULL before calling udm_ue_sbi_discover_and_send");
                return false;
            }

            r = udm_ue_sbi_discover_and_send(OGS_SBI_SERVICE_TYPE_NAMF_MT, NULL, build_request_for_namf_mt_5g_Srvcc_Info, udm_ue, stream,UDM_SBI_NO_STATE, message);
           
            ogs_expect(r == OGS_OK);
            ogs_assert(r != OGS_ERROR);
            break;

        DEFAULT
        ogs_error("Invalid resource name [%s]",
            message->h.resource.component[1]);
            return false;
        END

    return true;
    

}



bool udm_nudm_mt_handle_provide_loc_info_get(udm_ue_t *udm_ue, ogs_sbi_stream_t *stream, ogs_sbi_message_t *message)
{

    ogs_assert(udm_ue);
    ogs_assert(stream);
    ogs_assert(message);
    int r ;
    OpenAPI_ue_info_t *ue_info;
   
    SWITCH(message->h.resource.component[1])
        CASE(OGS_SBI_RESOURCE_NAME_PROVIDE_LOCATION_INFO)
            if (!stream) {
                ogs_error("Stream is NULL before calling udm_ue_sbi_discover_and_send");
                return false;
            }

            r = udm_ue_sbi_discover_and_send(OGS_SBI_SERVICE_TYPE_NAMF_LOC, NULL, build_request_for_namf_mt_provide_loc_info, udm_ue, stream,UDM_SBI_NO_STATE, message);
           
            ogs_expect(r == OGS_OK);
            ogs_assert(r != OGS_ERROR);
            break;
            
            
        
        DEFAULT
        ogs_error("Invalid resource name [%s]",
            message->h.resource.component[1]);
            return false;
        END

    return true;

}

// ........................... get nudm_mt ue_ifo and provide_loc_info end ..........................//


//................... handling the amf response start ...............................................//

bool udm_namf_mt_handle_ue_info(udm_ue_t *udm_ue, ogs_sbi_stream_t *stream, ogs_sbi_message_t *recvmsg){

    char *strerror = NULL;
    ogs_sbi_server_t *server = NULL;

    ogs_sbi_message_t sendmsg;
    ogs_sbi_header_t header;
    ogs_sbi_response_t *response = NULL;
    OpenAPI_ue_info_t *ue_info;

    int status;

    ogs_assert(udm_ue);
    ogs_assert(stream);
    server = ogs_sbi_server_from_stream(stream);
    ogs_assert(server);

    ogs_assert(recvmsg);

        if(recvmsg->UeContextInfo)
        {
            // printf("\n\n in case OGS_SBI_RESOURCE_NAME_TADS  in udm_namf_mt_handle_ue_info() \n\n");
            memset(&sendmsg, 0, sizeof(sendmsg));

            memset(&header, 0, sizeof(header));
            header.service.name = (char *)OGS_SBI_SERVICE_NAME_NUDM_MT;
            header.api.version = (char *)OGS_SBI_API_V1;
            header.resource.component[0] = udm_ue->supi;
            header.resource.component[1] =
                (char *)OGS_SBI_RESOURCE_NAME_TADS;
            
            sendmsg.http.location = ogs_sbi_server_uri(server, &header);
             
            OpenAPI_ue_context_info_t *UecontextInfo = NULL;
           
            sendmsg.UeInfo = (OpenAPI_ue_info_t *)malloc(sizeof(OpenAPI_ue_info_t));
            sendmsg.UeInfo->tads_info = (OpenAPI_ue_context_info_t* )malloc(sizeof(OpenAPI_ue_context_info_t));
            sendmsg.UeInfo->user_state = NULL;
            sendmsg.UeInfo->_5g_srvcc_info = NULL;
            
            
            sendmsg.UeInfo->tads_info = OpenAPI_ue_context_info_copy(UecontextInfo ,recvmsg->UeContextInfo);
            //sendmsg.UeInfo->tads_info = UecontextInfo;
            response = ogs_sbi_build_response(&sendmsg, OGS_SBI_HTTP_STATUS_OK);
            ogs_assert(response);
            ogs_assert(true == ogs_sbi_server_send_response(stream, response));

            ogs_free(sendmsg.http.location);
            OpenAPI_ue_context_info_free(sendmsg.UeInfo->tads_info);

            return true;
            
        }
        else{
            ogs_error("[%s] No tads ", udm_ue->supi);
            ogs_assert(true == ogs_sbi_server_send_error(stream, OGS_SBI_HTTP_STATUS_BAD_REQUEST,
                            recvmsg, "No tads", udm_ue->supi, NULL));
            return false;
        }

    return true;
}



bool udm_namf_mt_handle_provide_loc_info(
    udm_ue_t *udm_ue, ogs_sbi_stream_t *stream, ogs_sbi_message_t *recvmsg)
{
    char *strerror = NULL;
    ogs_sbi_server_t *server = NULL;

    ogs_sbi_message_t sendmsg;
    ogs_sbi_header_t header;
    ogs_sbi_response_t *response = NULL;
   
    OpenAPI_location_info_result_t *location_info_result;

    ogs_assert(udm_ue);
    ogs_assert(stream);
    server = ogs_sbi_server_from_stream(stream);
    ogs_assert(server);

    ogs_assert(recvmsg);


    SWITCH(recvmsg->h.method)
    CASE(OGS_SBI_HTTP_METHOD_POST)
        SWITCH(recvmsg->h.resource.component[1])
        CASE(OGS_SBI_RESOURCE_NAME_PROVIDE_LOCATION_INFO)
            
            memset(&sendmsg, 0, sizeof(sendmsg));

            memset(&header, 0, sizeof(header));
            header.service.name = (char *)OGS_SBI_SERVICE_NAME_NUDM_MT;
            header.api.version = (char *)OGS_SBI_API_V1;
            header.resource.component[0] = udm_ue->supi;
            header.resource.component[1] =
                (char *)OGS_SBI_RESOURCE_NAME_LOCATION_INFO_RESULT;
            
            sendmsg.http.location = ogs_sbi_server_uri(server, &header);

             OpenAPI_location_info_result_t *LocationInfoResult ; 


            if(!recvmsg->ProvideLocInfo)
            {
                ogs_error("[%s] No ProvideLocInfo", udm_ue->supi);
                ogs_assert(true ==
                   ogs_sbi_server_send_error(stream, OGS_SBI_HTTP_STATUS_BAD_REQUEST,
                                             recvmsg, "No ProvideLocInfo", udm_ue->supi, NULL));
                return false;
            }
            LocationInfoResult = (OpenAPI_location_info_result_t *)malloc(sizeof(OpenAPI_location_info_result_t));
            //memset(&LocationInfoResult,0, sizeof(OpenAPI_location_info_result_t));
            LocationInfoResult->current_loc = recvmsg->ProvideLocInfo->current_loc;

            
            LocationInfoResult->tai = (OpenAPI_tai_t*)malloc(sizeof(OpenAPI_tai_t));
            LocationInfoResult->tai->tac = (char*)malloc(sizeof(recvmsg->ProvideLocInfo->location->nr_location->tai->tac));
            snprintf(LocationInfoResult->tai->tac,sizeof(recvmsg->ProvideLocInfo->location->nr_location->tai->tac),"%s",
            recvmsg->ProvideLocInfo->location->nr_location->tai->tac);

            LocationInfoResult->tai->plmn_id = OpenAPI_plmn_id_create(recvmsg->ProvideLocInfo->location->nr_location->tai->plmn_id->mcc,
            recvmsg->ProvideLocInfo->location->nr_location->tai->plmn_id->mnc);
            LocationInfoResult->tai->plmn_id = recvmsg->ProvideLocInfo->location->nr_location->tai->plmn_id;
            LocationInfoResult->tai->nid = NULL;


            LocationInfoResult->ncgi = (OpenAPI_ncgi_t*)malloc(sizeof(OpenAPI_ncgi_t));
            LocationInfoResult->ncgi->plmn_id = OpenAPI_plmn_id_create(recvmsg->ProvideLocInfo->location->nr_location->ncgi->plmn_id->mcc,
            recvmsg->ProvideLocInfo->location->nr_location->ncgi->plmn_id->mnc);
            LocationInfoResult->ncgi->plmn_id = recvmsg->ProvideLocInfo->location->nr_location->ncgi->plmn_id;
            LocationInfoResult->ncgi->nid = NULL;

            if(recvmsg->ProvideLocInfo->location->nr_location->ncgi->nr_cell_id){
                LocationInfoResult->ncgi->nr_cell_id = (char*)malloc(sizeof(recvmsg->ProvideLocInfo->location->nr_location->ncgi->nr_cell_id));
                snprintf(LocationInfoResult->ncgi->nr_cell_id,sizeof(recvmsg->ProvideLocInfo->location->nr_location->ncgi->nr_cell_id),"%s",
                recvmsg->ProvideLocInfo->location->nr_location->ncgi->nr_cell_id);
            }
            LocationInfoResult->ecgi = NULL;
            LocationInfoResult->amf_instance_id = NULL;
            LocationInfoResult->smsf_instance_id = NULL;
            LocationInfoResult->geo_info =  NULL;
            LocationInfoResult->timezone = NULL;
            LocationInfoResult->supported_features = NULL;
            LocationInfoResult->v_plmn_id = NULL;
        
            sendmsg.LocationInfoResult = OpenAPI_location_info_result_copy(sendmsg.LocationInfoResult, LocationInfoResult);
            response = ogs_sbi_build_response(&sendmsg, OGS_SBI_HTTP_STATUS_OK);
            ogs_assert(response);
            ogs_assert(true == ogs_sbi_server_send_response(stream, response));

            ogs_free(sendmsg.http.location);
            OpenAPI_location_info_result_free(sendmsg.LocationInfoResult);
            // OpenAPI_plmn_id_free(LocationInfoResult->tai->plmn_id);
            free(LocationInfoResult->tai->tac);
            free(LocationInfoResult->tai);

            //OpenAPI_plmn_id_free(LocationInfoResult->ncgi->plmn_id);
            free(LocationInfoResult->ncgi->nr_cell_id);
            free(LocationInfoResult->ncgi);
            break;

        DEFAULT
            strerror = ogs_msprintf("[%s] Invalid resource name [%s]",
                    udm_ue->supi, recvmsg->h.resource.component[1]);
            ogs_assert(strerror);

            ogs_error("%s", strerror);
            ogs_assert(true ==
                ogs_sbi_server_send_error(
                    stream, OGS_SBI_HTTP_STATUS_BAD_REQUEST,
                    recvmsg, strerror, NULL, NULL));
            ogs_free(strerror);
            return false;
        END
        break;
    DEFAULT
            strerror = ogs_msprintf("[%s] Invalid http method [%s]",
                    udm_ue->supi, recvmsg->h.method);
            ogs_assert(strerror);

            ogs_error("%s", strerror);
            ogs_assert(true ==
                ogs_sbi_server_send_error(
                    stream, OGS_SBI_HTTP_STATUS_BAD_REQUEST,
                    recvmsg, strerror, NULL, NULL));
            ogs_free(strerror);
            return false;
    END


 return true;

}

// .................................. handling amf response end .........................................//