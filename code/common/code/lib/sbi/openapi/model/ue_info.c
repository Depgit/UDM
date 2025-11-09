/*

AUTHOR : VIJAY KUMAR (5898)
DATE : 19 DEC 2024

*/


#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "ue_info.h"

OpenAPI_ue_info_t *OpenAPI_ue_info_create(
    OpenAPI_ue_context_info_t *tads_info,
    OpenAPI_model_5_gs_user_state_t *user_state,
    OpenAPI_model_5_g_srvcc_info_t *_5g_srvcc_info
)
{
    OpenAPI_ue_info_t *ue_info_local_var = ogs_malloc(sizeof(OpenAPI_ue_info_t));
    ogs_assert(ue_info_local_var);

    ue_info_local_var->tads_info = tads_info;
    ue_info_local_var->user_state = user_state;
    ue_info_local_var->_5g_srvcc_info = _5g_srvcc_info;

    return ue_info_local_var;
}

void OpenAPI_ue_info_free(OpenAPI_ue_info_t *ue_info)
{
    OpenAPI_lnode_t *node = NULL;

    if (NULL == ue_info) {
        return;
    }
    if (ue_info->tads_info) {
        OpenAPI_ue_context_info_free(ue_info->tads_info);
        ue_info->tads_info = NULL;
    }
    if (ue_info->user_state) {
        OpenAPI_model_5_gs_user_state_free(ue_info->user_state);
        ue_info->user_state = NULL;
    }
    if (ue_info->_5g_srvcc_info) {
        OpenAPI_model_5_g_srvcc_info_free(ue_info->_5g_srvcc_info);
        ue_info->_5g_srvcc_info = NULL;
    }
    ogs_free(ue_info);
}

cJSON *OpenAPI_ue_info_convertToJSON(OpenAPI_ue_info_t *ue_info)
{
    cJSON *item = NULL;
    OpenAPI_lnode_t *node = NULL;

    if (ue_info == NULL) {
        ogs_error("OpenAPI_ue_info_convertToJSON() failed [UeInfo]");
        return NULL;
    }

    item = cJSON_CreateObject();
    if (ue_info->tads_info) {
    cJSON *tads_info_local_JSON = OpenAPI_ue_context_info_convertToJSON(ue_info->tads_info);
    if (tads_info_local_JSON == NULL) {
        ogs_error("OpenAPI_ue_info_convertToJSON() failed [tads_info]");
        goto end;
    }
    cJSON_AddItemToObject(item, "tadsInfo", tads_info_local_JSON);
    if (item->child == NULL) {
        ogs_error("OpenAPI_ue_info_convertToJSON() failed [tads_info]");
        goto end;
    }
    }

    if (ue_info->user_state) {
    cJSON *user_state_local_JSON = OpenAPI_model_5_gs_user_state_convertToJSON(ue_info->user_state);
    if (user_state_local_JSON == NULL) {
        ogs_error("OpenAPI_ue_info_convertToJSON() failed [user_state]");
        goto end;
    }
    cJSON_AddItemToObject(item, "userState", user_state_local_JSON);
    if (item->child == NULL) {
        ogs_error("OpenAPI_ue_info_convertToJSON() failed [user_state]");
        goto end;
    }
    }

    if (ue_info->_5g_srvcc_info) {
    printf("\n\n  before OpenAPI_model_5_g_srvcc_info_convertToJSON(ue_info->_5g_srvcc_info) \n\n");
    cJSON *_5g_srvcc_info_local_JSON = OpenAPI_model_5_g_srvcc_info_convertToJSON(ue_info->_5g_srvcc_info);
    printf("\n\n after OpenAPI_model_5_g_srvcc_info_convertToJSON(ue_info->_5g_srvcc_info) \n\n");
    if (_5g_srvcc_info_local_JSON == NULL) {
        ogs_error("OpenAPI_ue_info_convertToJSON() failed [_5g_srvcc_info]");
        goto end;
    }
    cJSON_AddItemToObject(item, "5gSrvccInfo", _5g_srvcc_info_local_JSON);
    if (item->child == NULL) {
        ogs_error("OpenAPI_ue_info_convertToJSON() failed [_5g_srvcc_info]");
        goto end;
    }
    }

end:
    return item;
}

OpenAPI_ue_info_t *OpenAPI_ue_info_parseFromJSON(cJSON *ue_infoJSON)
{
    OpenAPI_ue_info_t *ue_info_local_var = NULL;
    OpenAPI_lnode_t *node = NULL;
    cJSON *tads_info = NULL;
    OpenAPI_ue_context_info_t *tads_info_local_nonprim = NULL;
    cJSON *user_state = NULL;
    OpenAPI_model_5_gs_user_state_t *user_state_local_nonprim = NULL;
    cJSON *_5g_srvcc_info = NULL;
    OpenAPI_model_5_g_srvcc_info_t *_5g_srvcc_info_local_nonprim = NULL;
    tads_info = cJSON_GetObjectItemCaseSensitive(ue_infoJSON, "tadsInfo");
    if (tads_info) {
    tads_info_local_nonprim = OpenAPI_ue_context_info_parseFromJSON(tads_info);
    if (!tads_info_local_nonprim) {
        ogs_error("OpenAPI_ue_context_info_parseFromJSON failed [tads_info]");
        goto end;
    }
    }

    user_state = cJSON_GetObjectItemCaseSensitive(ue_infoJSON, "userState");
    if (user_state) {
    user_state_local_nonprim = OpenAPI_model_5_gs_user_state_parseFromJSON(user_state);
    if (!user_state_local_nonprim) {
        ogs_error("OpenAPI_model_5_gs_user_state_parseFromJSON failed [user_state]");
        goto end;
    }
    }

    _5g_srvcc_info = cJSON_GetObjectItemCaseSensitive(ue_infoJSON, "5gSrvccInfo");
    if (_5g_srvcc_info) {
    _5g_srvcc_info_local_nonprim = OpenAPI_model_5_g_srvcc_info_parseFromJSON(_5g_srvcc_info);
    if (!_5g_srvcc_info_local_nonprim) {
        ogs_error("OpenAPI_model_5_g_srvcc_info_parseFromJSON failed [_5g_srvcc_info]");
        goto end;
    }
    }

    ue_info_local_var = OpenAPI_ue_info_create (
        tads_info ? tads_info_local_nonprim : NULL,
        user_state ? user_state_local_nonprim : NULL,
        _5g_srvcc_info ? _5g_srvcc_info_local_nonprim : NULL
    );

    return ue_info_local_var;
end:
    if (tads_info_local_nonprim) {
        OpenAPI_ue_context_info_free(tads_info_local_nonprim);
        tads_info_local_nonprim = NULL;
    }
    if (user_state_local_nonprim) {
        OpenAPI_model_5_gs_user_state_free(user_state_local_nonprim);
        user_state_local_nonprim = NULL;
    }
    if (_5g_srvcc_info_local_nonprim) {
        OpenAPI_model_5_g_srvcc_info_free(_5g_srvcc_info_local_nonprim);
        _5g_srvcc_info_local_nonprim = NULL;
    }
    return NULL;
}

OpenAPI_ue_info_t *OpenAPI_ue_info_copy(OpenAPI_ue_info_t *dst, OpenAPI_ue_info_t *src)
{
    cJSON *item = NULL;
    char *content = NULL;
    printf("\n\n OpenAPI_ue_info_copy \n\n");
    ogs_assert(src);
    item = OpenAPI_ue_info_convertToJSON(src);
    if (!item) {
        ogs_error("OpenAPI_ue_info_convertToJSON() failed");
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

    OpenAPI_ue_info_free(dst);
    dst = OpenAPI_ue_info_parseFromJSON(item);
    cJSON_Delete(item);

    printf("\n\n OpenAPI_ue_info_copy success \n\n");


    return dst;
}

