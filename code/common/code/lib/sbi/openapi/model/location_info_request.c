/*

AUTHOR : VIJAY KUMAR (5898)
DATE : 19 DEC 2024

*/


#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "location_info_request.h"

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
)
{
    OpenAPI_location_info_request_t *location_info_request_local_var = ogs_malloc(sizeof(OpenAPI_location_info_request_t));
    ogs_assert(location_info_request_local_var);

    location_info_request_local_var->is_req5gs_loc = is_req5gs_loc;
    location_info_request_local_var->req5gs_loc = req5gs_loc;
    location_info_request_local_var->is_req_current_loc = is_req_current_loc;
    location_info_request_local_var->req_current_loc = req_current_loc;
    location_info_request_local_var->is_req_rat_type = is_req_rat_type;
    location_info_request_local_var->req_rat_type = req_rat_type;
    location_info_request_local_var->is_req_time_zone = is_req_time_zone;
    location_info_request_local_var->req_time_zone = req_time_zone;
    location_info_request_local_var->is_req_serving_node = is_req_serving_node;
    location_info_request_local_var->req_serving_node = req_serving_node;
    location_info_request_local_var->supported_features = supported_features;

    return location_info_request_local_var;
}

void OpenAPI_location_info_request_free(OpenAPI_location_info_request_t *location_info_request)
{
    OpenAPI_lnode_t *node = NULL;

    if (NULL == location_info_request) {
        return;
    }
    if (location_info_request->supported_features) {
        ogs_free(location_info_request->supported_features);
        location_info_request->supported_features = NULL;
    }
    ogs_free(location_info_request);
}

cJSON *OpenAPI_location_info_request_convertToJSON(OpenAPI_location_info_request_t *location_info_request)
{
    cJSON *item = NULL;
    OpenAPI_lnode_t *node = NULL;

    if (location_info_request == NULL) {
        ogs_error("OpenAPI_location_info_request_convertToJSON() failed [LocationInfoRequest]");
        return NULL;
    }

    item = cJSON_CreateObject();
    if (location_info_request->is_req5gs_loc) {
    if (cJSON_AddBoolToObject(item, "req5gsLoc", location_info_request->req5gs_loc) == NULL) {
        ogs_error("OpenAPI_location_info_request_convertToJSON() failed [req5gs_loc]");
        goto end;
    }
    }

    if (location_info_request->is_req_current_loc) {
    if (cJSON_AddBoolToObject(item, "reqCurrentLoc", location_info_request->req_current_loc) == NULL) {
        ogs_error("OpenAPI_location_info_request_convertToJSON() failed [req_current_loc]");
        goto end;
    }
    }

    if (location_info_request->is_req_rat_type) {
    if (cJSON_AddBoolToObject(item, "reqRatType", location_info_request->req_rat_type) == NULL) {
        ogs_error("OpenAPI_location_info_request_convertToJSON() failed [req_rat_type]");
        goto end;
    }
    }

    if (location_info_request->is_req_time_zone) {
    if (cJSON_AddBoolToObject(item, "reqTimeZone", location_info_request->req_time_zone) == NULL) {
        ogs_error("OpenAPI_location_info_request_convertToJSON() failed [req_time_zone]");
        goto end;
    }
    }

    if (location_info_request->is_req_serving_node) {
    if (cJSON_AddBoolToObject(item, "reqServingNode", location_info_request->req_serving_node) == NULL) {
        ogs_error("OpenAPI_location_info_request_convertToJSON() failed [req_serving_node]");
        goto end;
    }
    }

    if (location_info_request->supported_features) {
    if (cJSON_AddStringToObject(item, "supportedFeatures", location_info_request->supported_features) == NULL) {
        ogs_error("OpenAPI_location_info_request_convertToJSON() failed [supported_features]");
        goto end;
    }
    }

end:
    return item;
}

OpenAPI_location_info_request_t *OpenAPI_location_info_request_parseFromJSON(cJSON *location_info_requestJSON)
{
    OpenAPI_location_info_request_t *location_info_request_local_var = NULL;
    OpenAPI_lnode_t *node = NULL;
    cJSON *req5gs_loc = NULL;
    cJSON *req_current_loc = NULL;
    cJSON *req_rat_type = NULL;
    cJSON *req_time_zone = NULL;
    cJSON *req_serving_node = NULL;
    cJSON *supported_features = NULL;
    req5gs_loc = cJSON_GetObjectItemCaseSensitive(location_info_requestJSON, "req5gsLoc");
    if (req5gs_loc) {
    if (!cJSON_IsBool(req5gs_loc)) {
        ogs_error("OpenAPI_location_info_request_parseFromJSON() failed [req5gs_loc]");
        goto end;
    }
    }

    req_current_loc = cJSON_GetObjectItemCaseSensitive(location_info_requestJSON, "reqCurrentLoc");
    if (req_current_loc) {
    if (!cJSON_IsBool(req_current_loc)) {
        ogs_error("OpenAPI_location_info_request_parseFromJSON() failed [req_current_loc]");
        goto end;
    }
    }

    req_rat_type = cJSON_GetObjectItemCaseSensitive(location_info_requestJSON, "reqRatType");
    if (req_rat_type) {
    if (!cJSON_IsBool(req_rat_type)) {
        ogs_error("OpenAPI_location_info_request_parseFromJSON() failed [req_rat_type]");
        goto end;
    }
    }

    req_time_zone = cJSON_GetObjectItemCaseSensitive(location_info_requestJSON, "reqTimeZone");
    if (req_time_zone) {
    if (!cJSON_IsBool(req_time_zone)) {
        ogs_error("OpenAPI_location_info_request_parseFromJSON() failed [req_time_zone]");
        goto end;
    }
    }

    req_serving_node = cJSON_GetObjectItemCaseSensitive(location_info_requestJSON, "reqServingNode");
    if (req_serving_node) {
    if (!cJSON_IsBool(req_serving_node)) {
        ogs_error("OpenAPI_location_info_request_parseFromJSON() failed [req_serving_node]");
        goto end;
    }
    }

    supported_features = cJSON_GetObjectItemCaseSensitive(location_info_requestJSON, "supportedFeatures");
    if (supported_features) {
    if (!cJSON_IsString(supported_features) && !cJSON_IsNull(supported_features)) {
        ogs_error("OpenAPI_location_info_request_parseFromJSON() failed [supported_features]");
        goto end;
    }
    }

    location_info_request_local_var = OpenAPI_location_info_request_create (
        req5gs_loc ? true : false,
        req5gs_loc ? req5gs_loc->valueint : 0,
        req_current_loc ? true : false,
        req_current_loc ? req_current_loc->valueint : 0,
        req_rat_type ? true : false,
        req_rat_type ? req_rat_type->valueint : 0,
        req_time_zone ? true : false,
        req_time_zone ? req_time_zone->valueint : 0,
        req_serving_node ? true : false,
        req_serving_node ? req_serving_node->valueint : 0,
        supported_features && !cJSON_IsNull(supported_features) ? ogs_strdup(supported_features->valuestring) : NULL
    );

    return location_info_request_local_var;
end:
    return NULL;
}

OpenAPI_location_info_request_t *OpenAPI_location_info_request_copy(OpenAPI_location_info_request_t *dst, OpenAPI_location_info_request_t *src)
{
    cJSON *item = NULL;
    char *content = NULL;

    ogs_assert(src);
    item = OpenAPI_location_info_request_convertToJSON(src);
    if (!item) {
        ogs_error("OpenAPI_location_info_request_convertToJSON() failed");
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

    OpenAPI_location_info_request_free(dst);
    dst = OpenAPI_location_info_request_parseFromJSON(item);
    cJSON_Delete(item);

    return dst;
}

