/*

AUTHOR : VIJAY KUMAR (5898)
DATE : 19 DEC 2024

*/



#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "model_5_g_srvcc_info.h"

OpenAPI_model_5_g_srvcc_info_t *OpenAPI_model_5_g_srvcc_info_create(
    int ue5_g_srvcc_capability,
    char *stn_sr,
    char *c_msisdn
)
{
    OpenAPI_model_5_g_srvcc_info_t *model_5_g_srvcc_info_local_var = ogs_malloc(sizeof(OpenAPI_model_5_g_srvcc_info_t));
    ogs_assert(model_5_g_srvcc_info_local_var);

    model_5_g_srvcc_info_local_var->ue5_g_srvcc_capability = ue5_g_srvcc_capability;
    model_5_g_srvcc_info_local_var->stn_sr = stn_sr;
    model_5_g_srvcc_info_local_var->c_msisdn = c_msisdn;

    return model_5_g_srvcc_info_local_var;
}

void OpenAPI_model_5_g_srvcc_info_free(OpenAPI_model_5_g_srvcc_info_t *model_5_g_srvcc_info)
{
    OpenAPI_lnode_t *node = NULL;

    if (NULL == model_5_g_srvcc_info) {
        return;
    }
    if (model_5_g_srvcc_info->stn_sr) {
        ogs_free(model_5_g_srvcc_info->stn_sr);
        model_5_g_srvcc_info->stn_sr = NULL;
    }
    if (model_5_g_srvcc_info->c_msisdn) {
        ogs_free(model_5_g_srvcc_info->c_msisdn);
        model_5_g_srvcc_info->c_msisdn = NULL;
    }
    ogs_free(model_5_g_srvcc_info);
}

cJSON *OpenAPI_model_5_g_srvcc_info_convertToJSON(OpenAPI_model_5_g_srvcc_info_t *model_5_g_srvcc_info)
{
    cJSON *item = NULL;
    OpenAPI_lnode_t *node = NULL;

    if (model_5_g_srvcc_info == NULL) {
        ogs_error("OpenAPI_model_5_g_srvcc_info_convertToJSON() failed [5GSrvccInfo]");
        return NULL;
    }

    printf("\n\n before cJSON_AddBoolToObject for  model_5_g_srvcc_info->ue5_g_srvcc_capability \n\n");
    item = cJSON_CreateObject();
    if (cJSON_AddBoolToObject(item, "ue5GSrvccCapability", model_5_g_srvcc_info->ue5_g_srvcc_capability) == NULL) {
        ogs_error("OpenAPI_model_5_g_srvcc_info_convertToJSON() failed [ue5_g_srvcc_capability]");
        goto end;
    }
    printf("\n\n after cJSON_AddBoolToObject for  model_5_g_srvcc_info->ue5_g_srvcc_capability \n\n");
    printf("\n\n model_5_g_srvcc_info->stn_sr: %s \n\n",model_5_g_srvcc_info->stn_sr);
    if (model_5_g_srvcc_info->stn_sr) {
    if (cJSON_AddStringToObject(item, "stnSr", model_5_g_srvcc_info->stn_sr) == NULL) {
        ogs_error("OpenAPI_model_5_g_srvcc_info_convertToJSON() failed [stn_sr]");
        goto end;
    }
    }
    printf("\n\n after cJSON_AddBoolToObject for  model_5_g_srvcc_info->stn_sr \n\n");
    if (model_5_g_srvcc_info->c_msisdn) {
    if (cJSON_AddStringToObject(item, "cMsisdn", model_5_g_srvcc_info->c_msisdn) == NULL) {
        ogs_error("OpenAPI_model_5_g_srvcc_info_convertToJSON() failed [c_msisdn]");
        goto end;
    }
    }
    printf("\n\n after cJSON_AddBoolToObject for  model_5_g_srvcc_info->c_msisdn \n\n");

end:
    return item;
}

OpenAPI_model_5_g_srvcc_info_t *OpenAPI_model_5_g_srvcc_info_parseFromJSON(cJSON *model_5_g_srvcc_infoJSON)
{
    OpenAPI_model_5_g_srvcc_info_t *model_5_g_srvcc_info_local_var = NULL;
    OpenAPI_lnode_t *node = NULL;
    cJSON *ue5_g_srvcc_capability = NULL;
    cJSON *stn_sr = NULL;
    cJSON *c_msisdn = NULL;
    ue5_g_srvcc_capability = cJSON_GetObjectItemCaseSensitive(model_5_g_srvcc_infoJSON, "ue5GSrvccCapability");
    if (!ue5_g_srvcc_capability) {
        ogs_error("OpenAPI_model_5_g_srvcc_info_parseFromJSON() failed [ue5_g_srvcc_capability]");
        goto end;
    }
    if (!cJSON_IsBool(ue5_g_srvcc_capability)) {
        ogs_error("OpenAPI_model_5_g_srvcc_info_parseFromJSON() failed [ue5_g_srvcc_capability]");
        goto end;
    }

    stn_sr = cJSON_GetObjectItemCaseSensitive(model_5_g_srvcc_infoJSON, "stnSr");
    if (stn_sr) {
    if (!cJSON_IsString(stn_sr) && !cJSON_IsNull(stn_sr)) {
        ogs_error("OpenAPI_model_5_g_srvcc_info_parseFromJSON() failed [stn_sr]");
        goto end;
    }
    }

    c_msisdn = cJSON_GetObjectItemCaseSensitive(model_5_g_srvcc_infoJSON, "cMsisdn");
    if (c_msisdn) {
    if (!cJSON_IsString(c_msisdn) && !cJSON_IsNull(c_msisdn)) {
        ogs_error("OpenAPI_model_5_g_srvcc_info_parseFromJSON() failed [c_msisdn]");
        goto end;
    }
    }

    model_5_g_srvcc_info_local_var = OpenAPI_model_5_g_srvcc_info_create (
        
        ue5_g_srvcc_capability->valueint,
        stn_sr && !cJSON_IsNull(stn_sr) ? ogs_strdup(stn_sr->valuestring) : NULL,
        c_msisdn && !cJSON_IsNull(c_msisdn) ? ogs_strdup(c_msisdn->valuestring) : NULL
    );

    return model_5_g_srvcc_info_local_var;
end:
    return NULL;
}

OpenAPI_model_5_g_srvcc_info_t *OpenAPI_model_5_g_srvcc_info_copy(OpenAPI_model_5_g_srvcc_info_t *dst, OpenAPI_model_5_g_srvcc_info_t *src)
{
    cJSON *item = NULL;
    char *content = NULL;

    ogs_assert(src);
    item = OpenAPI_model_5_g_srvcc_info_convertToJSON(src);
    if (!item) {
        ogs_error("OpenAPI_model_5_g_srvcc_info_convertToJSON() failed");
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

    OpenAPI_model_5_g_srvcc_info_free(dst);
    dst = OpenAPI_model_5_g_srvcc_info_parseFromJSON(item);
    cJSON_Delete(item);

    return dst;
}

