/*

AUTHOR : VIJAY KUMAR (5898)
DATE : 19 DEC 2024

*/


#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "ue_context_info_class.h"

OpenAPI_ue_context_info_class_t *OpenAPI_ue_context_info_class_create(
    char *info_class
)
{
    OpenAPI_ue_context_info_class_t *ue_context_info_class_local_var = ogs_malloc(sizeof(OpenAPI_ue_context_info_class_t));
    ogs_assert(ue_context_info_class_local_var);
    ue_context_info_class_local_var->info_class = info_class;       // vijay 


    return ue_context_info_class_local_var;
}

void OpenAPI_ue_context_info_class_free(OpenAPI_ue_context_info_class_t *ue_context_info_class)
{
    OpenAPI_lnode_t *node = NULL;

    if (NULL == ue_context_info_class) {
        return;
    }
// .......................... vijay changes start ..................................//

    if (ue_context_info_class->info_class) {
        ogs_free(ue_context_info_class->info_class);
        ue_context_info_class->info_class = NULL;
    }

// .......................... vijay changes end ...................................//


    ogs_free(ue_context_info_class);
}

cJSON *OpenAPI_ue_context_info_class_convertToJSON(OpenAPI_ue_context_info_class_t *ue_context_info_class)
{
    cJSON *item = NULL;
    OpenAPI_lnode_t *node = NULL;

    if (ue_context_info_class == NULL) {
        ogs_error("OpenAPI_ue_context_info_class_convertToJSON() failed [UeContextInfoClass]");
        return NULL;
    }

    item = cJSON_CreateObject();

// ........................ vijay changes start ................................................//
    if (ue_context_info_class->info_class) {
    if (cJSON_AddStringToObject(item, "info-class", ue_context_info_class->info_class) == NULL) {
        ogs_error("OpenAPI_ue_context_info_class_convertToJSON() failed [info_class]");
        goto end;
    }
    }
// ....................... vijay changes end ...................................................//

end:
    return item;
}

OpenAPI_ue_context_info_class_t *OpenAPI_ue_context_info_class_parseFromJSON(cJSON *ue_context_info_classJSON)
{
    OpenAPI_ue_context_info_class_t *ue_context_info_class_local_var = NULL;
    OpenAPI_lnode_t *node = NULL;
    cJSON *info_class = NULL;                  // vijay 

// ....................... vijay changes start .............................................//
    info_class = cJSON_GetObjectItemCaseSensitive(ue_context_info_classJSON, "info-class");
    if (info_class) {
    if (!cJSON_IsString(info_class) && !cJSON_IsNull(info_class)) {
        ogs_error("OpenAPI_ue_context_info_parseFromJSON() failed [info_class]");
        goto end;
    }
    }

    ue_context_info_class_local_var = OpenAPI_ue_context_info_class_create (
        info_class && !cJSON_IsNull(info_class) ? ogs_strdup(info_class->valuestring) : NULL
    );

// ....................... vijay changes start .............................................//


    return ue_context_info_class_local_var;
end:
    return NULL;
}

OpenAPI_ue_context_info_class_t *OpenAPI_ue_context_info_class_copy(OpenAPI_ue_context_info_class_t *dst, OpenAPI_ue_context_info_class_t *src)
{
    cJSON *item = NULL;
    char *content = NULL;

    ogs_assert(src);
    item = OpenAPI_ue_context_info_class_convertToJSON(src);
    if (!item) {
        ogs_error("OpenAPI_ue_context_info_class_convertToJSON() failed");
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

    OpenAPI_ue_context_info_class_free(dst);
    dst = OpenAPI_ue_context_info_class_parseFromJSON(item);
    cJSON_Delete(item);

    return dst;
}

