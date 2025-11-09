

#ifndef OGS_SBI_H
#define OGS_SBI_H

#include "crypt/ogs-crypt.h"
#include "app/ogs-app.h"

#if defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wstrict-prototypes"
#endif

#define OGS_SBI_DISABLE_NETWORK_SERVICE_REQUEST_WHILE_ACTIVATING 1

#include "model/nf_profile.h"
#include "model/nf_group_cond.h"
#include "model/smf_info.h"
#include "model/problem_details.h"
#include "model/subscription_data.h"
#include "model/notification_data.h"
#include "model/search_result.h"
#include "model/authentication_info.h"
#include "model/authentication_info_request.h"
#include "model/authentication_info_result.h"
#include "model/authentication_subscription.h"
#include "model/confirmation_data.h"
#include "model/confirmation_data_response.h"
#include "model/auth_event.h"
#include "model/amf3_gpp_access_registration.h"
#include "model/amf3_gpp_access_registration_modification.h"
//........................ vijay changes start.........................//
#include "model/ue_info.h"
#include "model/amf_non3_gpp_access_registration.h"
#include "model/amf_non3_gpp_access_registration_modification.h"
#include "model/ue_context_info_class_any_of.h"
#include "model/location_info_request.h"
#include "model/location_info_result.h"
#include "model/ue_context_info.h"
#include "model/ue_context_info_class.h"
#include "model/_5_gs_user_state_any_of.h"
#include "model/model_5_gs_user_state.h"
#include "model/model_5_g_srvcc_info.h"
#include "model/provide_loc_info.h"
// ........................ vijay changes end..........................//

#include "model/smsf_registration.h"
#include "model/smf_registration.h"
#include "model/access_and_mobility_subscription_data.h"
#include "model/smf_selection_subscription_data.h"
#include "model/ue_context_in_smf_data.h"
#include "model/sm_context_create_data.h"
#include "model/sm_context_created_data.h"
#include "model/sm_context_create_error.h"
#include "model/sm_context_update_data.h"
#include "model/sm_context_updated_data.h"
#include "model/sm_context_update_error.h"
#include "model/sm_context_release_data.h"
#include "model/sm_context_released_data.h"
#include "model/session_management_subscription_data.h"
#include "model/n1_n2_message_transfer_req_data.h"
#include "model/n1_n2_message_transfer_rsp_data.h"
#include "model/n1_n2_msg_txfr_failure_notification.h"
#include "model/sm_context_status_notification.h"
#include "model/policy_association.h"
#include "model/am_policy_data.h"
#include "model/sm_policy_context_data.h"
#include "model/sm_policy_decision.h"
#include "model/sm_policy_data.h"
#include "model/sm_policy_delete_data.h"
//Code updated Namin
#include "model/sm_policy_update_context_data.h"

#include "model/slice_info_for_pdu_session.h"
#include "model/authorized_network_slice_info.h"
//Namin
#include "model/pcf_binding.h"
#include "model/pcf_binding_patch.h"

#include "model/app_session_context.h"
#include "model/app_session_context_update_data_patch.h"
#include "model/policy_update.h"
#include "model/sm_policy_notification.h"
#include "model/termination_notification.h"
#include "model/deregistration_data.h"
#include "model/sdm_subscription.h"
#include "model/modification_notification.h"
#include "model/sec_negotiate_req_data.h"
#include "model/sec_negotiate_rsp_data.h"
#include "model/patch_item.h"
#include "model/ue_authentication_ctx.h"
#include "model/ue_context_transfer_req_data.h"
#include "model/ue_context_transfer_rsp_data.h"
#include "model/send_cdr.h"
#include "model/ext_snssai.h"
#include "model/plmn_id.h"
#include "model/pcf_info.h"
/* #ifdef _NEF_SUPPORT_ */

#include "model/identity_data.h"	        //NEF Support
#include "model/id_translation_result.h"	//NEF Support

/* endif */ /* _NEF_SUPPORT_ */


#include "custom/links.h"

#if defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

#define OGS_SBI_INSIDE

#include "sbi/types.h"
#include "sbi/conv.h"
#include "sbi/timer.h"
#include "sbi/message.h"

#include "sbi/server.h"
#include "sbi/client.h"
#include "sbi/context.h"

#include "sbi/nf-sm.h"

#include "sbi/nnrf-build.h"
#include "sbi/nnrf-handler.h"
#include "sbi/nnrf-path.h"

#include "sbi/path.h"

#undef OGS_SBI_INSIDE

#ifdef __cplusplus
extern "C" {
#endif

extern int __ogs_sbi_domain;

#undef OGS_LOG_DOMAIN
#define OGS_LOG_DOMAIN __ogs_sbi_domain

#ifdef __cplusplus
}
#endif

#endif /* OGS_SBI_H */
