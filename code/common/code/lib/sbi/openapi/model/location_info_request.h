/*

AUTHOR : VIJAY KUMAR (5898)
DATE : 19 DEC 2024

*/

/*
 * location_info_request.h
 *
 * Represents information to be sent in a location information request. It contains the requested information, i.e. current location, local time zone, RAT type, or serving node identity only.
 */

#ifndef _OpenAPI_location_info_request_H_
#define _OpenAPI_location_info_request_H_

#include <string.h>
#include "../external/cJSON.h"
#include "../include/list.h"
#include "../include/keyValuePair.h"
#include "../include/binary.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct OpenAPI_location_info_request_s OpenAPI_location_info_request_t;
typedef struct OpenAPI_location_info_request_s {
    bool is_req5gs_loc;
    int req5gs_loc;
    bool is_req_current_loc;
    int req_current_loc;
    bool is_req_rat_type;
    int req_rat_type;
    bool is_req_time_zone;
    int req_time_zone;
    bool is_req_serving_node;
    int req_serving_node;
    char *supported_features;
} OpenAPI_location_info_request_t;

OpenAPI_location_info_request_t *OpenAPI_location_info_request_create(
    bool is_req5gs_loc,
    int req5gs_loc,
    bool is_req_current_loc,
    int req_current_loc,
    bool is_req_rat_type,
    int req_rat_type,
    bool is_req_time_zone,
    int req_time_zone,
    bool is_req_serving_node,
    int req_serving_node,
    char *supported_features
);
void OpenAPI_location_info_request_free(OpenAPI_location_info_request_t *location_info_request);
OpenAPI_location_info_request_t *OpenAPI_location_info_request_parseFromJSON(cJSON *location_info_requestJSON);
cJSON *OpenAPI_location_info_request_convertToJSON(OpenAPI_location_info_request_t *location_info_request);
OpenAPI_location_info_request_t *OpenAPI_location_info_request_copy(OpenAPI_location_info_request_t *dst, OpenAPI_location_info_request_t *src);

#ifdef __cplusplus
}
#endif

#endif /* _OpenAPI_location_info_request_H_ */

