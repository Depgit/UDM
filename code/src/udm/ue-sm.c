/*
 * Copyright (C) 2019,2020 by Sukchan Lee <acetcom@gmail.com>
 *
 * This file is part of Open5GS.
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Affero General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

#include "sbi-path.h"
#include "nnrf-handler.h"
#include "nudm-handler.h"
#include "nudr-handler.h"
#include "namf-handler.h"         // vijay

void udm_ue_state_initial(ogs_fsm_t *s, udm_event_t *e)
{
    ogs_assert(s);

    OGS_FSM_TRAN(s, &udm_ue_state_operational);
}

void udm_ue_state_final(ogs_fsm_t *s, udm_event_t *e)
{
}

void udm_ue_state_operational(ogs_fsm_t *s, udm_event_t *e)
{

    udm_ue_t *udm_ue = NULL;

    ogs_sbi_stream_t *stream = NULL;
    ogs_pool_id_t stream_id = OGS_INVALID_POOL_ID;
    ogs_sbi_message_t *message = NULL;
    int r;

    ogs_assert(s);
    ogs_assert(e);

    udm_sm_debug(e);

    udm_ue = udm_ue_find_by_id(e->udm_ue_id);
    ogs_assert(udm_ue);

    switch (e->h.id) {
    case OGS_FSM_ENTRY_SIG:
        break;

    case OGS_FSM_EXIT_SIG:
        break;

    case OGS_EVENT_SBI_SERVER:
        message = e->h.sbi.message;
        ogs_assert(message);

        stream_id = OGS_POINTER_TO_UINT(e->h.sbi.data);
        ogs_assert(stream_id >= OGS_MIN_POOL_ID &&
                stream_id <= OGS_MAX_POOL_ID);

        stream = ogs_sbi_stream_find_by_id(stream_id);
        if (!stream) {
            ogs_error("STREAM has already been removed [%d]", stream_id);
            break;
        }

        SWITCH(message->h.service.name)
        // ........................... vijay changes start .............................//

        CASE(OGS_SBI_SERVICE_NAME_NUDM_MT)
            SWITCH(message->h.method)
            CASE(OGS_SBI_HTTP_METHOD_GET)
                udm_nudm_mt_handle_ue_info_get(udm_ue, stream, message);
                break;
            CASE(OGS_SBI_HTTP_METHOD_POST)
                SWITCH(message->h.resource.component[1])
                CASE(OGS_SBI_RESOURCE_NAME_PROVIDE_LOCATION_INFO)
                    udm_nudm_mt_handle_provide_loc_info_get(udm_ue, stream, message);
                    break;

                DEFAULT
                    ogs_error("[%s] Invalid resource name [%s]",
                            udm_ue->suci, message->h.resource.component[1]);
                    ogs_assert(true ==
                        ogs_sbi_server_send_error(stream,
                            OGS_SBI_HTTP_STATUS_BAD_REQUEST, message,
                            "Invalid resource name", message->h.method, NULL));
                END
                break;
            DEFAULT
                ogs_error("[%s] Invalid HTTP method [%s]",
                        udm_ue->suci, message->h.method);
                ogs_assert(true ==
                    ogs_sbi_server_send_error(stream,
                        OGS_SBI_HTTP_STATUS_FORBIDDEN, message,
                        "Invalid HTTP method", message->h.method, NULL));
            END
            break;


// ........................... vijay changes end ...............................//
        CASE(OGS_SBI_SERVICE_NAME_NUDM_UEAU)
            SWITCH(message->h.method)
            CASE(OGS_SBI_HTTP_METHOD_POST)
                SWITCH(message->h.resource.component[1])
                CASE(OGS_SBI_RESOURCE_NAME_SECURITY_INFORMATION)
                    udm_nudm_ueau_handle_get(udm_ue, stream, message);
                    break;
                CASE(OGS_SBI_RESOURCE_NAME_AUTH_EVENTS)
                    udm_nudm_ueau_handle_result_confirmation_inform(
                            udm_ue, stream, message);
                    break;
                DEFAULT
                    ogs_error("[%s] Invalid resource name [%s]",
                            udm_ue->suci, message->h.resource.component[1]);
                    ogs_assert(true ==
                        ogs_sbi_server_send_error(stream,
                            OGS_SBI_HTTP_STATUS_BAD_REQUEST, message,
                            "Invalid resource name", message->h.method, NULL));
                END
                break;

            CASE(OGS_SBI_HTTP_METHOD_PUT)
                SWITCH(message->h.resource.component[1])
                CASE(OGS_SBI_RESOURCE_NAME_AUTH_EVENTS)
                    udm_nudm_ueau_handle_result_confirmation_inform(
                            udm_ue, stream, message);
                    break;
                DEFAULT
                    ogs_error("[%s] Invalid resource name [%s]",
                            udm_ue->suci, message->h.resource.component[1]);
                    ogs_assert(true ==
                        ogs_sbi_server_send_error(stream,
                            OGS_SBI_HTTP_STATUS_BAD_REQUEST, message,
                            "Invalid resource name", message->h.method, NULL));
                END
                break;

            DEFAULT
                ogs_error("[%s] Invalid HTTP method [%s]",
                        udm_ue->suci, message->h.method);
                ogs_assert(true ==
                    ogs_sbi_server_send_error(stream,
                        OGS_SBI_HTTP_STATUS_FORBIDDEN, message,
                        "Invalid HTTP method", message->h.method, NULL));
            END
            break;

        CASE(OGS_SBI_SERVICE_NAME_NUDM_UECM)
            SWITCH(message->h.method)

            //AMF//SMSF
            CASE(OGS_SBI_HTTP_METHOD_PUT)
                SWITCH(message->h.resource.component[1])
                    CASE(OGS_SBI_RESOURCE_NAME_REGISTRATIONS)

                        if(message->Amf3GppAccessRegistration)
                        {
                                udm_nudm_uecm_handle_amf_registration(
                                        udm_ue, stream, message);
                        }
                        if(message->AmfNon3GppAccessRegistration) // Deepak error resolve
                        {
                                udm_nudm_uecm_handle_amf_registration(
                                        udm_ue, stream, message);
                        }

                        if(message->Smsf3GppAccessRegistration)
                        {
                             udm_nudm_uecm_handle_smsf_registration(
                                        udm_ue, stream, message);
                        }

                        if(message->SmsfNon3GppAccessRegistration) // Deepak smsf
                        {
                             udm_nudm_uecm_handle_smsf_registration(
                                        udm_ue, stream, message);
                        }


                    break;

                    DEFAULT
                    ogs_error("[%s] Invalid resource name [%s]",
                            udm_ue->suci, message->h.resource.component[1]);
                    ogs_assert(true ==
                        ogs_sbi_server_send_error(stream,
                            OGS_SBI_HTTP_STATUS_BAD_REQUEST, message,
                            "Invalid HTTP method", message->h.method, NULL));
            END
            break;

            CASE(OGS_SBI_HTTP_METHOD_DELETE) // smsf

                SWITCH(message->h.resource.component[2])
                    CASE(OGS_SBI_RESOURCE_NAME_SMSF_3GPP_ACCESS) // dereg ajay
                       
                        udm_nudm_uecm_handle_smsf_deregistration(
                                udm_ue, stream, message); 
                        break;

                    CASE(OGS_SBI_RESOURCE_NAME_SMSF_NON_3GPP_ACCESS)

                        udm_nudm_uecm_handle_smsf_deregistration(
                                udm_ue, stream, message); 
                        break;

                    DEFAULT
                        ogs_error("[%s] Invalid resource name [%s]",
                                udm_ue->suci, message->h.resource.component[1]);
                        ogs_assert(true ==
                            ogs_sbi_server_send_error(stream,
                                OGS_SBI_HTTP_STATUS_BAD_REQUEST, message,
                                "Invalid HTTP method", message->h.method, NULL));
                        END
                    break;

            CASE(OGS_SBI_HTTP_METHOD_PATCH)
                SWITCH(message->h.resource.component[1])
                CASE(OGS_SBI_RESOURCE_NAME_REGISTRATIONS)
                    if(message->Amf3GppAccessRegistrationModification) // Deepak Modified for handling both the access type separately
                        udm_nudm_uecm_handle_amf_registration_update(
                                udm_ue, stream, message);
                    else if(message->AmfNon3GppAccessRegistrationModification)
                        udm_nudm_uecm_handle_amf_registration_update(
                                udm_ue, stream, message);
                    
                    break;


                DEFAULT
                    ogs_error("[%s] Invalid resource name [%s]",
                            udm_ue->suci, message->h.resource.component[1]);
                    ogs_assert(true ==
                        ogs_sbi_server_send_error(stream,
                            OGS_SBI_HTTP_STATUS_BAD_REQUEST, message,
                            "Invalid HTTP method", message->h.method, NULL));
                END
                break;

  
            CASE(OGS_SBI_HTTP_METHOD_GET)
                SWITCH(message->h.resource.component[1])
                CASE(OGS_SBI_RESOURCE_NAME_REGISTRATIONS)

                    if(!strcmp(message->h.resource.component[2],OGS_SBI_RESOURCE_NAME_AMF_3GPP_ACCESS))
                    {
                        r = udm_nudm_uecm_handle_amf_registration_get(udm_ue, stream, message);
                        if (!r)
                        {
                            ogs_assert(true ==
                                ogs_sbi_server_send_error(stream,
                                    OGS_SBI_HTTP_STATUS_FORBIDDEN, message,
                                    "Invalid UE Identifier", message->h.method, NULL));
                        }
                        break;
                    }
                    if(!strcmp(message->h.resource.component[2],OGS_SBI_RESOURCE_NAME_AMF_NON_3GPP_ACCESS)) //  Deepak Modified
                    {
                        r = udm_nudm_uecm_handle_amf_registration_get(udm_ue, stream, message);
                        if (!r)
                        {
                            ogs_assert(true ==
                                ogs_sbi_server_send_error(stream,
                                    OGS_SBI_HTTP_STATUS_FORBIDDEN, message,
                                    "Invalid UE Identifier", message->h.method, NULL));
                        }
                        break;
                    }
                
                    if(!strcmp(message->h.resource.component[2],OGS_SBI_RESOURCE_NAME_SMSF_3GPP_ACCESS))
                    {
                        r = udm_nudm_uecm_handle_smsf_registration_get(udm_ue, stream, message);
                        if (!r)
                        {
                            ogs_assert(true ==
                                ogs_sbi_server_send_error(stream,
                                    OGS_SBI_HTTP_STATUS_FORBIDDEN, message,
                                    "Invalid UE Identifier", message->h.method, NULL));
                        }
                        break;
                    }
                    if(!strcmp(message->h.resource.component[2],OGS_SBI_RESOURCE_NAME_SMSF_NON_3GPP_ACCESS)) // Deepak smsf
                    {
                        r = udm_nudm_uecm_handle_smsf_registration_get(udm_ue, stream, message);
                        if (!r)
                        {
                            ogs_assert(true ==
                                ogs_sbi_server_send_error(stream,
                                    OGS_SBI_HTTP_STATUS_FORBIDDEN, message,
                                    "Invalid UE Identifier", message->h.method, NULL));
                        }
                        break;
                    }


                DEFAULT
                    ogs_error("[%s] Invalid resource name [%s]",
                            udm_ue->suci, message->h.resource.component[1]);
                    ogs_assert(true ==
                        ogs_sbi_server_send_error(stream,
                            OGS_SBI_HTTP_STATUS_BAD_REQUEST, message,
                            "Invalid resource name", message->h.method, NULL));
                END
                break;

            DEFAULT
                ogs_error("[%s] Invalid HTTP method [%s]",
                        udm_ue->suci, message->h.method);
                ogs_assert(true ==
                    ogs_sbi_server_send_error(stream,
                        OGS_SBI_HTTP_STATUS_FORBIDDEN, message,
                        "Invalid HTTP method", message->h.method, NULL));
            END
            break;

        CASE(OGS_SBI_SERVICE_NAME_NUDM_SDM)
            SWITCH(message->h.method)

            CASE(OGS_SBI_HTTP_METHOD_GET)
                SWITCH(message->h.resource.component[1])
                CASE(OGS_SBI_RESOURCE_NAME_AM_DATA)
                CASE(OGS_SBI_RESOURCE_NAME_SMF_SELECT_DATA)
                CASE(OGS_SBI_RESOURCE_NAME_SM_DATA)
                    r = udm_ue_sbi_discover_and_send(
                            OGS_SBI_SERVICE_TYPE_NUDR_DR, NULL,
                            udm_nudr_dr_build_query_subscription_provisioned,
                            udm_ue, stream,UDM_SBI_NO_STATE, message); // Deepak nssai
                    ogs_expect(r == OGS_OK);
                    ogs_assert(r != OGS_ERROR);
                    break;
                // Deepak nssai
                CASE(OGS_SBI_RESOURCE_NAME_NSSAI) // Deepak nssai
                    r = udm_ue_sbi_discover_and_send(
                            OGS_SBI_SERVICE_TYPE_NUDR_DR, NULL,
                            udm_nudr_dr_build_query_subscription_provisioned,
                            udm_ue, stream, UDM_SBI_UE_PROVISIONED_NSSAI_ONLY,
                            message);
                    ogs_expect(r == OGS_OK);
                    ogs_assert(r != OGS_ERROR);
                    break;
                // Deepak nssai end

                CASE(OGS_SBI_RESOURCE_NAME_UE_CONTEXT_IN_SMF_DATA)
                    udm_nudm_sdm_handle_subscription_provisioned(
                            udm_ue, stream, message);
                    break;
                
                // Deepak sdm
                CASE(OGS_SBI_RESOURCE_NAME_UE_CONTEXT_IN_SMSF_DATA)
                    udm_nudm_sdm_handle_subscription_provisioned(
                            udm_ue, stream, message);
                    break;
                
                CASE(OGS_SBI_RESOURCE_NAME_SMS_MANAGEMENT_SUBSCRIPTION_DATA)
                    udm_nudm_sdm_handle_subscription_provisioned(
                            udm_ue, stream, message);
                    break;

                
                // Deepak sdm
		
		/* #ifdef _NEF_SUPPORT_ */

                CASE(OGS_SBI_RESOURCE_NAME_ID_TRANSLATION_RESULT) /* retrieve a UE's SUPI */ /* Added by Prabhat */
                    r = udm_ue_sbi_discover_and_send(
                            OGS_SBI_SERVICE_TYPE_NUDR_DR, NULL,
                            udm_nudr_dr_build_query_identity_data,
                            udm_ue, stream,UDM_SBI_NO_STATE, message);
                    ogs_expect(r == OGS_OK);
                    ogs_assert(r != OGS_ERROR);
//                    printf("UE-SM UDM BEFORE BREAK\n");
                    break;

                /* #endif */ /* _NEF_SUPPORT_ */

                DEFAULT
                    ogs_error("[%s] Invalid resource name [%s]",
                            udm_ue->suci, message->h.resource.component[1]);
                    ogs_assert(true ==
                        ogs_sbi_server_send_error(stream,
                            OGS_SBI_HTTP_STATUS_BAD_REQUEST, message,
                            "Invalid resource name", message->h.method, NULL));
                END
                break;

            CASE(OGS_SBI_HTTP_METHOD_POST)
                SWITCH(message->h.resource.component[1])

                CASE(OGS_SBI_RESOURCE_NAME_SDM_SUBSCRIPTIONS) // subscribe ajay
                    
                    udm_nudm_sdm_handle_subscription_create(
                            udm_ue, stream, message);
                    break;

                DEFAULT
                    ogs_error("[%s] Invalid resource name [%s]",
                            udm_ue->suci, message->h.resource.component[1]);
                    ogs_assert(true ==
                        ogs_sbi_server_send_error(stream,
                            OGS_SBI_HTTP_STATUS_BAD_REQUEST, message,
                            "Invalid resource name", message->h.method, NULL));
                END
                break;

            CASE(OGS_SBI_HTTP_METHOD_DELETE)        
                SWITCH(message->h.resource.component[1])
                
                CASE(OGS_SBI_RESOURCE_NAME_SDM_SUBSCRIPTIONS) // unsubscribe ajay

                    udm_nudm_sdm_handle_subscription_delete(
                            udm_ue, stream, message);
                    break;

                DEFAULT
                    ogs_error("[%s] Invalid resource name [%s]",
                            udm_ue->suci, message->h.resource.component[1]);
                    ogs_assert(true ==
                        ogs_sbi_server_send_error(stream,
                            OGS_SBI_HTTP_STATUS_BAD_REQUEST, message,
                            "Invalid resource name", message->h.method, NULL));
                END
                break;
            DEFAULT
                ogs_error("[%s] Invalid HTTP method [%s]",
                        udm_ue->supi, message->h.method);
                ogs_assert(true ==
                    ogs_sbi_server_send_error(stream,
                        OGS_SBI_HTTP_STATUS_NOT_FOUND, message,
                        "Invalid HTTP method", message->h.method,
                        NULL));
            END
            break;

        DEFAULT
            ogs_error("Invalid API name [%s]", message->h.service.name);
            ogs_assert(true ==
                ogs_sbi_server_send_error(stream,
                    OGS_SBI_HTTP_STATUS_BAD_REQUEST, message,
                    "Invalid API name", message->h.service.name, NULL));
        END
        break;

    case OGS_EVENT_SBI_CLIENT:
        message = e->h.sbi.message;
        ogs_assert(message);

        udm_ue = udm_ue_find_by_id(e->udm_ue_id);
        ogs_assert(udm_ue);

        stream_id = OGS_POINTER_TO_UINT(e->h.sbi.data);
        ogs_assert(stream_id >= OGS_MIN_POOL_ID &&
                stream_id <= OGS_MAX_POOL_ID);

        stream = ogs_sbi_stream_find_by_id(stream_id);
        if (!stream) {
            ogs_error("STREAM has already been removed [%d]", stream_id);
            break;
        }

        SWITCH(message->h.service.name)
        CASE(OGS_SBI_SERVICE_NAME_NUDR_DR)
            SWITCH(message->h.resource.component[0])
            CASE(OGS_SBI_RESOURCE_NAME_SUBSCRIPTION_DATA)
                SWITCH(message->h.resource.component[2])
                CASE(OGS_SBI_RESOURCE_NAME_AUTHENTICATION_DATA)
                    // udm_nudr_dr_handle_subscription_authentication(
                    //         udm_ue, stream, message);
                    if (udm_nudr_dr_handle_subscription_authentication( // Deepak to handle authentication retrieval errors
                            udm_ue, stream, message) == false) {
                        ogs_error("udm_nudr_dr_handle_subscription_"
                                "authentication() failed");
                        OGS_FSM_TRAN(s, udm_ue_state_exception);
                    }
                    break;

                CASE(OGS_SBI_RESOURCE_NAME_CONTEXT_DATA)
                    // udm_nudr_dr_handle_subscription_context(
                    //         udm_ue, stream, message); // always called

                    if (udm_nudr_dr_handle_subscription_context( // Deepak to handle subscription context errors
                            udm_ue, stream, message) == false) {
                        ogs_error("udm_nudr_dr_handle_subscription"
                                "context() failed");
                        OGS_FSM_TRAN(s, udm_ue_state_exception);
                    }

                    break;

		/* #ifdef _NEF_SUPPORT_ */              //Added by Vaibhav

                CASE(OGS_SBI_RESOURCE_NAME_IDENTITY_DATA)
                    udm_nudr_dr_handle_identity_data(udm_ue, stream, message);
//                printf("Request handler completed\n");
                break;

            /* #endif */ /* _NEF_SUPPORT_ */
		

                DEFAULT
                    SWITCH(message->h.resource.component[3])
                    CASE(OGS_SBI_RESOURCE_NAME_PROVISIONED_DATA)
                        udm_nudr_dr_handle_subscription_provisioned(
                                udm_ue, stream, e->h.sbi.state, message);
                        break;

                    DEFAULT
                        ogs_error("Invalid resource name [%s]",
                                message->h.resource.component[2]);
                        ogs_assert_if_reached();
                    END
                END
                break;
            DEFAULT
                ogs_error("Invalid resource name [%s]",
                        message->h.resource.component[0]);
                ogs_assert_if_reached();
            END
            break;
        // ............................. vijay changes start .............................//

        CASE(OGS_SBI_SERVICE_NAME_NAMF_MT)
            SWITCH(message->h.method)
            CASE(OGS_SBI_HTTP_METHOD_GET)
            
                udm_namf_mt_handle_ue_info(
                        udm_ue, stream, message);
                break;
            
            DEFAULT
                ogs_error("Invalid HTTP method [%s]", message->h.method);
                ogs_assert(true ==
                    ogs_sbi_server_send_error(stream,
                    OGS_SBI_HTTP_STATUS_BAD_REQUEST, message,
                    "Invalid HTTP method", message->h.method,
                    NULL));
                
            END
            break;

        CASE(OGS_SBI_SERVICE_NAME_NAMF_LOC)
            SWITCH(message->h.resource.component[1])
            CASE(OGS_SBI_RESOURCE_NAME_PROVIDE_LOCATION_INFO)
               printf("\n\n OGS_SBI_CLIENT OGS_SBI_SERVICE_NAME_NAMF_LOC ue-sm.c\n\n ");
                udm_namf_mt_handle_provide_loc_info(
                        udm_ue, stream, message);
                break;

            DEFAULT
                ogs_error("Invalid resource name [%s]", message->h.resource.component[1]);
                ogs_assert(true ==
                    ogs_sbi_server_send_error(stream,
                    OGS_SBI_HTTP_STATUS_BAD_REQUEST, message,
                    "Invalid resource name", message->h.resource.component[1],
                    NULL));
                
            END
            break;
// ............................. vijay changes end ...............................//
        DEFAULT
            ogs_error("Invalid API name [%s]", message->h.service.name);
            ogs_assert(true ==
                ogs_sbi_server_send_error(stream,
                    OGS_SBI_HTTP_STATUS_BAD_REQUEST, message,
                    "Invalid API name", message->h.resource.component[0],
                    NULL));
        END
        break;

    default:
        ogs_error("[%s] Unknown event %s", udm_ue->suci, udm_event_get_name(e));
        break;
    }
}

void udm_ue_state_exception(ogs_fsm_t *s, udm_event_t *e)
{
    udm_ue_t *udm_ue = NULL;
    ogs_assert(s);
    ogs_assert(e);

    udm_sm_debug(e);

    udm_ue = udm_ue_find_by_id(e->udm_ue_id);
    ogs_assert(udm_ue);

    switch (e->h.id) {
    case OGS_FSM_ENTRY_SIG:
        break;

    case OGS_FSM_EXIT_SIG:
        break;

    default:
        ogs_error("[%s] Unknown event %s", udm_ue->suci, udm_event_get_name(e));
        break;
    }
}
