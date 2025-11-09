/*

AUTHOR : VIJAY KUMAR (5898)
DATE : 19 DEC 2024

*/

/*
 * _5_gs_user_state_any_of.h
 *
 * 
 */

#ifndef _OpenAPI__5_gs_user_state_any_of_H_
#define _OpenAPI__5_gs_user_state_any_of_H_

#include <string.h>
#include "../external/cJSON.h"
#include "../include/list.h"
#include "../include/keyValuePair.h"
#include "../include/binary.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum { OpenAPI__5_gs_user_state_any_of_NULL = 0, OpenAPI__5_gs_user_state_any_of_DEREGISTERED, OpenAPI__5_gs_user_state_any_of_CONNECTED_NOT_REACHABLE_FOR_PAGING, OpenAPI__5_gs_user_state_any_of_CONNECTED_REACHABLE_FOR_PAGING, OpenAPI__5_gs_user_state_any_of_NOT_PROVIDED_FROM_AMF } OpenAPI__5_gs_user_state_any_of_e;

char* OpenAPI__5_gs_user_state_any_of_ToString(OpenAPI__5_gs_user_state_any_of_e _5_gs_user_state_any_of);

OpenAPI__5_gs_user_state_any_of_e OpenAPI__5_gs_user_state_any_of_FromString(char* _5_gs_user_state_any_of);

#ifdef __cplusplus
}
#endif

#endif /* _OpenAPI__5_gs_user_state_any_of_H_ */

