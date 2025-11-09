/*

AUTHOR : VIJAY KUMAR (5898)
DATE : 19 DEC 2024

*/


#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "ue_context_info.h"

OpenAPI_ue_context_info_t *OpenAPI_ue_context_info_create(
    bool is_support_vo_ps,
    int support_vo_ps,
    bool is_support_vo_psn3gpp,
    int support_vo_psn3gpp,
    char *last_act_time,
    OpenAPI_access_type_e access_type,
    OpenAPI_rat_type_e rat_type,
    char *supported_features
)
{
    OpenAPI_ue_context_info_t *ue_context_info_local_var = ogs_malloc(sizeof(OpenAPI_ue_context_info_t));
    ogs_assert(ue_context_info_local_var);

    ue_context_info_local_var->is_support_vo_ps = is_support_vo_ps;
    ue_context_info_local_var->support_vo_ps = support_vo_ps;
    ue_context_info_local_var->is_support_vo_psn3gpp = is_support_vo_psn3gpp;
    ue_context_info_local_var->support_vo_psn3gpp = support_vo_psn3gpp;
    ue_context_info_local_var->last_act_time = last_act_time;
    ue_context_info_local_var->access_type = access_type;
    ue_context_info_local_var->rat_type = rat_type;
    ue_context_info_local_var->supported_features = supported_features;

    return ue_context_info_local_var;
}

void OpenAPI_ue_context_info_free(OpenAPI_ue_context_info_t *ue_context_info)
{
    OpenAPI_lnode_t *node = NULL;

    if (NULL == ue_context_info) {
        return;
    }
    printf("\n\n ue_context_info->last_act_time  [%s] \n\n", ue_context_info->last_act_time);
    if (ue_context_info->last_act_time) {
        ogs_free(ue_context_info->last_act_time);
        ue_context_info->last_act_time = NULL;
    }
    if (ue_context_info->supported_features) {
        ogs_free(ue_context_info->supported_features);
        ue_context_info->supported_features = NULL;
    }
    ogs_free(ue_context_info);
}

cJSON *OpenAPI_ue_context_info_convertToJSON(OpenAPI_ue_context_info_t *ue_context_info)
{
    cJSON *item = NULL;
    OpenAPI_lnode_t *node = NULL;

    if (ue_context_info == NULL) {
        ogs_error("OpenAPI_ue_context_info_convertToJSON() failed [UeContextInfo]");
        return NULL;
    }

    item = cJSON_CreateObject();
    if (ue_context_info->is_support_vo_ps) {
    if (cJSON_AddBoolToObject(item, "supportVoPS", ue_context_info->support_vo_ps) == NULL) {
        ogs_error("OpenAPI_ue_context_info_convertToJSON() failed [support_vo_ps]");
        goto end;
    }
    }
    if (ue_context_info->is_support_vo_psn3gpp) {
    if (cJSON_AddBoolToObject(item, "supportVoPSn3gpp", ue_context_info->support_vo_psn3gpp) == NULL) {
        ogs_error("OpenAPI_ue_context_info_convertToJSON() failed [support_vo_psn3gpp]");
        goto end;
    }
    }
    if (ue_context_info->last_act_time) {
    if (cJSON_AddStringToObject(item, "lastActTime", ue_context_info->last_act_time) == NULL) {
        ogs_error("OpenAPI_ue_context_info_convertToJSON() failed [last_act_time]");
        goto end;
    }
    }
    if (ue_context_info->access_type != OpenAPI_access_type_NULL) {
    if (cJSON_AddStringToObject(item, "accessType", OpenAPI_access_type_ToString(ue_context_info->access_type)) == NULL) {
        ogs_error("OpenAPI_ue_context_info_convertToJSON() failed [access_type]");
        goto end;
    }
    }
    if (ue_context_info->rat_type != OpenAPI_rat_type_NULL) {
    if (cJSON_AddStringToObject(item, "ratType", OpenAPI_rat_type_ToString(ue_context_info->rat_type)) == NULL) {
        ogs_error("OpenAPI_ue_context_info_convertToJSON() failed [rat_type]");
        goto end;
    }
    }
    if (ue_context_info->supported_features) {
    if (cJSON_AddStringToObject(item, "supportedFeatures", ue_context_info->supported_features) == NULL) {
        ogs_error("OpenAPI_ue_context_info_convertToJSON() failed [supported_features]");
        goto end;
    }
    }
end:
    return item;
}

OpenAPI_ue_context_info_t *OpenAPI_ue_context_info_parseFromJSON(cJSON *ue_context_infoJSON)
{
    OpenAPI_ue_context_info_t *ue_context_info_local_var = NULL;
    OpenAPI_lnode_t *node = NULL;
    cJSON *support_vo_ps = NULL;
    cJSON *support_vo_psn3gpp = NULL;
    cJSON *last_act_time = NULL;
    cJSON *access_type = NULL;
    OpenAPI_access_type_e access_typeVariable = 0;
    cJSON *rat_type = NULL;
    OpenAPI_rat_type_e rat_typeVariable = 0;
    cJSON *supported_features = NULL;
    support_vo_ps = cJSON_GetObjectItemCaseSensitive(ue_context_infoJSON, "supportVoPS");
    if (support_vo_ps) {
    if (!cJSON_IsBool(support_vo_ps)) {
        ogs_error("OpenAPI_ue_context_info_parseFromJSON() failed [support_vo_ps]");
        goto end;
    }
    }

    support_vo_psn3gpp = cJSON_GetObjectItemCaseSensitive(ue_context_infoJSON, "supportVoPSn3gpp");
    if (support_vo_psn3gpp) {
    if (!cJSON_IsBool(support_vo_psn3gpp)) {
        ogs_error("OpenAPI_ue_context_info_parseFromJSON() failed [support_vo_psn3gpp]");
        goto end;
    }
    }

    last_act_time = cJSON_GetObjectItemCaseSensitive(ue_context_infoJSON, "lastActTime");
    if (last_act_time) {
    if (!cJSON_IsString(last_act_time) && !cJSON_IsNull(last_act_time)) {
        ogs_error("OpenAPI_ue_context_info_parseFromJSON() failed [last_act_time]");
        goto end;
    }
    }

    access_type = cJSON_GetObjectItemCaseSensitive(ue_context_infoJSON, "accessType");
    if (access_type) {
    if (!cJSON_IsString(access_type)) {
        ogs_error("OpenAPI_ue_context_info_parseFromJSON() failed [access_type]");
        goto end;
    }
    access_typeVariable = OpenAPI_access_type_FromString(access_type->valuestring);
    }

    rat_type = cJSON_GetObjectItemCaseSensitive(ue_context_infoJSON, "ratType");
    if (rat_type) {
    if (!cJSON_IsString(rat_type)) {
        ogs_error("OpenAPI_ue_context_info_parseFromJSON() failed [rat_type]");
        goto end;
    }
    rat_typeVariable = OpenAPI_rat_type_FromString(rat_type->valuestring);
    }

    supported_features = cJSON_GetObjectItemCaseSensitive(ue_context_infoJSON, "supportedFeatures");
    if (supported_features) {
    if (!cJSON_IsString(supported_features) && !cJSON_IsNull(supported_features)) {
        ogs_error("OpenAPI_ue_context_info_parseFromJSON() failed [supported_features]");
        goto end;
    }
    }

    ue_context_info_local_var = OpenAPI_ue_context_info_create (
        support_vo_ps ? true : false,
        support_vo_ps ? support_vo_ps->valueint : 0,
        support_vo_psn3gpp ? true : false,
        support_vo_psn3gpp ? support_vo_psn3gpp->valueint : 0,
        last_act_time && !cJSON_IsNull(last_act_time) ? ogs_strdup(last_act_time->valuestring) : NULL,
        access_type ? access_typeVariable : 0,
        rat_type ? rat_typeVariable : 0,
        supported_features && !cJSON_IsNull(supported_features) ? ogs_strdup(supported_features->valuestring) : NULL
    );

    return ue_context_info_local_var;
end:
    return NULL;
}

OpenAPI_ue_context_info_t *OpenAPI_ue_context_info_copy(OpenAPI_ue_context_info_t *dst, OpenAPI_ue_context_info_t *src)
{
    cJSON *item = NULL;
    char *content = NULL;
    ogs_assert(src);
    item = OpenAPI_ue_context_info_convertToJSON(src);

    if (!item) {
        ogs_error("OpenAPI_ue_context_info_convertToJSON() failed");
        return NULL;
    }

    content = cJSON_Print(item);
    cJSON_Delete(item);
    

    if (!content) {
        ogs_error("cJSON_Print() failed");
        return NULL;
    }
    
    item = cJSON_Parse(content);
    ogs_free(content);
    if (!item) {
        ogs_error("cJSON_Parse() failed");
        return NULL;
    }
    OpenAPI_ue_context_info_free(dst);
    dst = OpenAPI_ue_context_info_parseFromJSON(item);
    cJSON_Delete(item);
    return dst;
}

