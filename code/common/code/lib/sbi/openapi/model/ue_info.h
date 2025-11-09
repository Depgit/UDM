/*

AUTHOR : VIJAY KUMAR (5898)
DATE : 19 DEC 2024

*/

/*
 * ue_info.h
 *
 * Represents UE information.
 */

#ifndef _OpenAPI_ue_info_H_
#define _OpenAPI_ue_info_H_

#include <string.h>
#include "../external/cJSON.h"
#include "../include/list.h"
#include "../include/keyValuePair.h"
#include "../include/binary.h"
#include "model_5_g_srvcc_info.h"
#include "model_5_gs_user_state.h"
#include "ue_context_info.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct OpenAPI_ue_info_s OpenAPI_ue_info_t;
typedef struct OpenAPI_ue_info_s {
    OpenAPI_ue_context_info_t *tads_info;
    struct OpenAPI_model_5_gs_user_state_s *user_state;
    struct OpenAPI_model_5_g_srvcc_info_s *_5g_srvcc_info;
} OpenAPI_ue_info_t;

OpenAPI_ue_info_t *OpenAPI_ue_info_create(
    OpenAPI_ue_context_info_t *tads_info,
    OpenAPI_model_5_gs_user_state_t *user_state,
    OpenAPI_model_5_g_srvcc_info_t *_5g_srvcc_info
);
void OpenAPI_ue_info_free(OpenAPI_ue_info_t *ue_info);
OpenAPI_ue_info_t *OpenAPI_ue_info_parseFromJSON(cJSON *ue_infoJSON);
cJSON *OpenAPI_ue_info_convertToJSON(OpenAPI_ue_info_t *ue_info);
OpenAPI_ue_info_t *OpenAPI_ue_info_copy(OpenAPI_ue_info_t *dst, OpenAPI_ue_info_t *src);

#ifdef __cplusplus
}
#endif

#endif /* _OpenAPI_ue_info_H_ */

