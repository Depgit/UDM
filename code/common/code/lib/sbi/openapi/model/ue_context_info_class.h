/*

AUTHOR : VIJAY KUMAR (5898)
DATE : 19 DEC 2024

*/

/*
 * ue_context_info_class.h
 *
 * Indicates the UE Context information class
 */

#ifndef _OpenAPI_ue_context_info_class_H_
#define _OpenAPI_ue_context_info_class_H_

#include <string.h>
#include "../external/cJSON.h"
#include "../include/list.h"
#include "../include/keyValuePair.h"
#include "../include/binary.h"
#include "ue_context_info_class_any_of.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct OpenAPI_ue_context_info_class_s OpenAPI_ue_context_info_class_t;
typedef struct OpenAPI_ue_context_info_class_s {
    char *info_class;              
} OpenAPI_ue_context_info_class_t;

OpenAPI_ue_context_info_class_t *OpenAPI_ue_context_info_class_create(
    char *info_class
);
void OpenAPI_ue_context_info_class_free(OpenAPI_ue_context_info_class_t *ue_context_info_class);
OpenAPI_ue_context_info_class_t *OpenAPI_ue_context_info_class_parseFromJSON(cJSON *ue_context_info_classJSON);
cJSON *OpenAPI_ue_context_info_class_convertToJSON(OpenAPI_ue_context_info_class_t *ue_context_info_class);
OpenAPI_ue_context_info_class_t *OpenAPI_ue_context_info_class_copy(OpenAPI_ue_context_info_class_t *dst, OpenAPI_ue_context_info_class_t *src);

#ifdef __cplusplus
}
#endif

#endif /* _OpenAPI_ue_context_info_class_H_ */

