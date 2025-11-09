/*

AUTHOR : VIJAY KUMAR (5898)
DATE : 19 DEC 2024

*/


#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "model_5_gs_user_state.h"

OpenAPI_model_5_gs_user_state_t *OpenAPI_model_5_gs_user_state_create(
)
{
    OpenAPI_model_5_gs_user_state_t *model_5_gs_user_state_local_var = ogs_malloc(sizeof(OpenAPI_model_5_gs_user_state_t));
    ogs_assert(model_5_gs_user_state_local_var);


    return model_5_gs_user_state_local_var;
}

void OpenAPI_model_5_gs_user_state_free(OpenAPI_model_5_gs_user_state_t *model_5_gs_user_state)
{
    OpenAPI_lnode_t *node = NULL;

    if (NULL == model_5_gs_user_state) {
        return;
    }
    ogs_free(model_5_gs_user_state);
}

cJSON *OpenAPI_model_5_gs_user_state_convertToJSON(OpenAPI_model_5_gs_user_state_t *model_5_gs_user_state)
{
    cJSON *item = NULL;
    OpenAPI_lnode_t *node = NULL;

    if (model_5_gs_user_state == NULL) {
        ogs_error("OpenAPI_model_5_gs_user_state_convertToJSON() failed [5GsUserState]");
        return NULL;
    }

    item = cJSON_CreateObject();
end:
    return item;
}

OpenAPI_model_5_gs_user_state_t *OpenAPI_model_5_gs_user_state_parseFromJSON(cJSON *model_5_gs_user_stateJSON)
{
    OpenAPI_model_5_gs_user_state_t *model_5_gs_user_state_local_var = NULL;
    OpenAPI_lnode_t *node = NULL;
    model_5_gs_user_state_local_var = OpenAPI_model_5_gs_user_state_create (
    );

    return model_5_gs_user_state_local_var;
end:
    return NULL;
}

OpenAPI_model_5_gs_user_state_t *OpenAPI_model_5_gs_user_state_copy(OpenAPI_model_5_gs_user_state_t *dst, OpenAPI_model_5_gs_user_state_t *src)
{
    cJSON *item = NULL;
    char *content = NULL;

    ogs_assert(src);
    item = OpenAPI_model_5_gs_user_state_convertToJSON(src);
    if (!item) {
        ogs_error("OpenAPI_model_5_gs_user_state_convertToJSON() failed");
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

    OpenAPI_model_5_gs_user_state_free(dst);
    dst = OpenAPI_model_5_gs_user_state_parseFromJSON(item);
    cJSON_Delete(item);

    return dst;
}

