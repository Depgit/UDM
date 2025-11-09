/*

AUTHOR : VIJAY KUMAR (5898)
DATE : 19 DEC 2024

*/

/*
 * ue_context_info.h
 *
 * UE Context Information
 */

#ifndef _OpenAPI_ue_context_info_H_
#define _OpenAPI_ue_context_info_H_

#include <string.h>
#include "../external/cJSON.h"
#include "../include/list.h"
#include "../include/keyValuePair.h"
#include "../include/binary.h"
#include "access_type.h"
#include "rat_type.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct OpenAPI_ue_context_info_s OpenAPI_ue_context_info_t;
typedef struct OpenAPI_ue_context_info_s {
    bool is_support_vo_ps;
    int support_vo_ps;
    bool is_support_vo_psn3gpp;
    int support_vo_psn3gpp;
    char *last_act_time;
    OpenAPI_access_type_e access_type;
    OpenAPI_rat_type_e rat_type;
    char *supported_features;
} OpenAPI_ue_context_info_t;

OpenAPI_ue_context_info_t *OpenAPI_ue_context_info_create(
    bool is_support_vo_ps,
    int support_vo_ps,
    bool is_support_vo_psn3gpp,
    int support_vo_psn3gpp,
    char *last_act_time,
    OpenAPI_access_type_e access_type,
    OpenAPI_rat_type_e rat_type,
    char *supported_features
);
void OpenAPI_ue_context_info_free(OpenAPI_ue_context_info_t *ue_context_info);
OpenAPI_ue_context_info_t *OpenAPI_ue_context_info_parseFromJSON(cJSON *ue_context_infoJSON);
cJSON *OpenAPI_ue_context_info_convertToJSON(OpenAPI_ue_context_info_t *ue_context_info);
OpenAPI_ue_context_info_t *OpenAPI_ue_context_info_copy(OpenAPI_ue_context_info_t *dst, OpenAPI_ue_context_info_t *src);

#ifdef __cplusplus
}
#endif

#endif /* _OpenAPI_ue_context_info_H_ */

