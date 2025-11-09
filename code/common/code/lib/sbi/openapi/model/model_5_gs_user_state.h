/*

AUTHOR : VIJAY KUMAR (5898)
DATE : 19 DEC 2024

*/

/*
 * model_5_gs_user_state.h
 *
 * Describes the 5GS User State of a UE
 */

#ifndef _OpenAPI_model_5_gs_user_state_H_
#define _OpenAPI_model_5_gs_user_state_H_

#include <string.h>
#include "../external/cJSON.h"
#include "../include/list.h"
#include "../include/keyValuePair.h"
#include "../include/binary.h"
#include "_5_gs_user_state_any_of.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct OpenAPI_model_5_gs_user_state_s OpenAPI_model_5_gs_user_state_t;
typedef struct OpenAPI_model_5_gs_user_state_s {
} OpenAPI_model_5_gs_user_state_t;

OpenAPI_model_5_gs_user_state_t *OpenAPI_model_5_gs_user_state_create(
);
void OpenAPI_model_5_gs_user_state_free(OpenAPI_model_5_gs_user_state_t *model_5_gs_user_state);
OpenAPI_model_5_gs_user_state_t *OpenAPI_model_5_gs_user_state_parseFromJSON(cJSON *model_5_gs_user_stateJSON);
cJSON *OpenAPI_model_5_gs_user_state_convertToJSON(OpenAPI_model_5_gs_user_state_t *model_5_gs_user_state);
OpenAPI_model_5_gs_user_state_t *OpenAPI_model_5_gs_user_state_copy(OpenAPI_model_5_gs_user_state_t *dst, OpenAPI_model_5_gs_user_state_t *src);

#ifdef __cplusplus
}
#endif

#endif /* _OpenAPI_model_5_gs_user_state_H_ */

