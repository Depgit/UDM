/*

AUTHOR : VIJAY KUMAR (5898)
DATE : 19 DEC 2024

*/


#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "provide_loc_info.h"

OpenAPI_provide_loc_info_t *OpenAPI_provide_loc_info_create(
    bool is_current_loc,
    int current_loc,
    OpenAPI_user_location_t *location,
    OpenAPI_user_location_t *additional_location,
    OpenAPI_geographic_area_t *geo_info,
    bool is_location_age,
    int location_age,
    OpenAPI_rat_type_e rat_type,
    char *timezone,
    char *supported_features,
    OpenAPI_guami_t *old_guami
)
{
    OpenAPI_provide_loc_info_t *provide_loc_info_local_var = ogs_malloc(sizeof(OpenAPI_provide_loc_info_t));
    ogs_assert(provide_loc_info_local_var);

    provide_loc_info_local_var->is_current_loc = is_current_loc;
    provide_loc_info_local_var->current_loc = current_loc;
    provide_loc_info_local_var->location = location;
    provide_loc_info_local_var->additional_location = additional_location;
    provide_loc_info_local_var->geo_info = geo_info;
    provide_loc_info_local_var->is_location_age = is_location_age;
    provide_loc_info_local_var->location_age = location_age;
    provide_loc_info_local_var->rat_type = rat_type;
    provide_loc_info_local_var->timezone = timezone;
    provide_loc_info_local_var->supported_features = supported_features;
    provide_loc_info_local_var->old_guami = old_guami;

    return provide_loc_info_local_var;
}

void OpenAPI_provide_loc_info_free(OpenAPI_provide_loc_info_t *provide_loc_info)
{
    if (NULL == provide_loc_info) {
        return;
    }
    OpenAPI_lnode_t *node;
    OpenAPI_user_location_free(provide_loc_info->location);
    OpenAPI_user_location_free(provide_loc_info->additional_location);
    OpenAPI_geographic_area_free(provide_loc_info->geo_info);
    ogs_free(provide_loc_info->timezone);
    ogs_free(provide_loc_info->supported_features);
    OpenAPI_guami_free(provide_loc_info->old_guami);
    ogs_free(provide_loc_info);
}

cJSON *OpenAPI_provide_loc_info_convertToJSON(OpenAPI_provide_loc_info_t *provide_loc_info)
{
    cJSON *item = NULL;

    if (provide_loc_info == NULL) {
        ogs_error("OpenAPI_provide_loc_info_convertToJSON() failed [ProvideLocInfo]");
        return NULL;
    }

    item = cJSON_CreateObject();
    if (provide_loc_info->is_current_loc) {
    if (cJSON_AddBoolToObject(item, "currentLoc", provide_loc_info->current_loc) == NULL) {
        ogs_error("OpenAPI_provide_loc_info_convertToJSON() failed [current_loc]");
        goto end;
    }
    }

    if (provide_loc_info->location) {
    cJSON *location_local_JSON = OpenAPI_user_location_convertToJSON(provide_loc_info->location);
    if (location_local_JSON == NULL) {
        ogs_error("OpenAPI_provide_loc_info_convertToJSON() failed [location]");
        goto end;
    }
    cJSON_AddItemToObject(item, "location", location_local_JSON);
    if (item->child == NULL) {
        ogs_error("OpenAPI_provide_loc_info_convertToJSON() failed [location]");
        goto end;
    }
    }

    if (provide_loc_info->additional_location) {
    cJSON *additional_location_local_JSON = OpenAPI_user_location_convertToJSON(provide_loc_info->additional_location);
    if (additional_location_local_JSON == NULL) {
        ogs_error("OpenAPI_provide_loc_info_convertToJSON() failed [additional_location]");
        goto end;
    }
    cJSON_AddItemToObject(item, "additionalLocation", additional_location_local_JSON);
    if (item->child == NULL) {
        ogs_error("OpenAPI_provide_loc_info_convertToJSON() failed [additional_location]");
        goto end;
    }
    }

    if (provide_loc_info->geo_info) {
    cJSON *geo_info_local_JSON = OpenAPI_geographic_area_convertToJSON(provide_loc_info->geo_info);
    if (geo_info_local_JSON == NULL) {
        ogs_error("OpenAPI_provide_loc_info_convertToJSON() failed [geo_info]");
        goto end;
    }
    cJSON_AddItemToObject(item, "geoInfo", geo_info_local_JSON);
    if (item->child == NULL) {
        ogs_error("OpenAPI_provide_loc_info_convertToJSON() failed [geo_info]");
        goto end;
    }
    }

    if (provide_loc_info->is_location_age) {
    if (cJSON_AddNumberToObject(item, "locationAge", provide_loc_info->location_age) == NULL) {
        ogs_error("OpenAPI_provide_loc_info_convertToJSON() failed [location_age]");
        goto end;
    }
    }

    if (provide_loc_info->rat_type) {
    if (cJSON_AddStringToObject(item, "ratType", OpenAPI_rat_type_ToString(provide_loc_info->rat_type)) == NULL) {
        ogs_error("OpenAPI_provide_loc_info_convertToJSON() failed [rat_type]");
        goto end;
    }
    }

    if (provide_loc_info->timezone) {
    if (cJSON_AddStringToObject(item, "timezone", provide_loc_info->timezone) == NULL) {
        ogs_error("OpenAPI_provide_loc_info_convertToJSON() failed [timezone]");
        goto end;
    }
    }

    if (provide_loc_info->supported_features) {
    if (cJSON_AddStringToObject(item, "supportedFeatures", provide_loc_info->supported_features) == NULL) {
        ogs_error("OpenAPI_provide_loc_info_convertToJSON() failed [supported_features]");
        goto end;
    }
    }

    if (provide_loc_info->old_guami) {
    cJSON *old_guami_local_JSON = OpenAPI_guami_convertToJSON(provide_loc_info->old_guami);
    if (old_guami_local_JSON == NULL) {
        ogs_error("OpenAPI_provide_loc_info_convertToJSON() failed [old_guami]");
        goto end;
    }
    cJSON_AddItemToObject(item, "oldGuami", old_guami_local_JSON);
    if (item->child == NULL) {
        ogs_error("OpenAPI_provide_loc_info_convertToJSON() failed [old_guami]");
        goto end;
    }
    }

end:
    return item;
}

OpenAPI_provide_loc_info_t *OpenAPI_provide_loc_info_parseFromJSON(cJSON *provide_loc_infoJSON)
{
    OpenAPI_provide_loc_info_t *provide_loc_info_local_var = NULL;
    cJSON *current_loc = cJSON_GetObjectItemCaseSensitive(provide_loc_infoJSON, "currentLoc");

    if (current_loc) {
    if (!cJSON_IsBool(current_loc)) {
        ogs_error("OpenAPI_provide_loc_info_parseFromJSON() failed [current_loc]");
        goto end;
    }
    }

    cJSON *location = cJSON_GetObjectItemCaseSensitive(provide_loc_infoJSON, "location");

    OpenAPI_user_location_t *location_local_nonprim = NULL;
    if (location) {
    location_local_nonprim = OpenAPI_user_location_parseFromJSON(location);
    }

    cJSON *additional_location = cJSON_GetObjectItemCaseSensitive(provide_loc_infoJSON, "additionalLocation");

    OpenAPI_user_location_t *additional_location_local_nonprim = NULL;
    if (additional_location) {
    additional_location_local_nonprim = OpenAPI_user_location_parseFromJSON(additional_location);
    }

    cJSON *geo_info = cJSON_GetObjectItemCaseSensitive(provide_loc_infoJSON, "geoInfo");

    OpenAPI_geographic_area_t *geo_info_local_nonprim = NULL;
    if (geo_info) {
    geo_info_local_nonprim = OpenAPI_geographic_area_parseFromJSON(geo_info);
    }

    cJSON *location_age = cJSON_GetObjectItemCaseSensitive(provide_loc_infoJSON, "locationAge");

    if (location_age) {
    if (!cJSON_IsNumber(location_age)) {
        ogs_error("OpenAPI_provide_loc_info_parseFromJSON() failed [location_age]");
        goto end;
    }
    }

    cJSON *rat_type = cJSON_GetObjectItemCaseSensitive(provide_loc_infoJSON, "ratType");

    OpenAPI_rat_type_e rat_typeVariable;
    if (rat_type) {
    if (!cJSON_IsString(rat_type)) {
        ogs_error("OpenAPI_provide_loc_info_parseFromJSON() failed [rat_type]");
        goto end;
    }
    rat_typeVariable = OpenAPI_rat_type_FromString(rat_type->valuestring);
    }

    cJSON *timezone = cJSON_GetObjectItemCaseSensitive(provide_loc_infoJSON, "timezone");

    if (timezone) {
    if (!cJSON_IsString(timezone)) {
        ogs_error("OpenAPI_provide_loc_info_parseFromJSON() failed [timezone]");
        goto end;
    }
    }

    cJSON *supported_features = cJSON_GetObjectItemCaseSensitive(provide_loc_infoJSON, "supportedFeatures");

    if (supported_features) {
    if (!cJSON_IsString(supported_features)) {
        ogs_error("OpenAPI_provide_loc_info_parseFromJSON() failed [supported_features]");
        goto end;
    }
    }

    cJSON *old_guami = cJSON_GetObjectItemCaseSensitive(provide_loc_infoJSON, "oldGuami");

    OpenAPI_guami_t *old_guami_local_nonprim = NULL;
    if (old_guami) {
    old_guami_local_nonprim = OpenAPI_guami_parseFromJSON(old_guami);
    }

    provide_loc_info_local_var = OpenAPI_provide_loc_info_create (
        current_loc ? true : false,
        current_loc ? current_loc->valueint : 0,
        location ? location_local_nonprim : NULL,
        additional_location ? additional_location_local_nonprim : NULL,
        geo_info ? geo_info_local_nonprim : NULL,
        location_age ? true : false,
        location_age ? location_age->valuedouble : 0,
        rat_type ? rat_typeVariable : 0,
        timezone ? ogs_strdup(timezone->valuestring) : NULL,
        supported_features ? ogs_strdup(supported_features->valuestring) : NULL,
        old_guami ? old_guami_local_nonprim : NULL
    );

    return provide_loc_info_local_var;
end:
    return NULL;
}

OpenAPI_provide_loc_info_t *OpenAPI_provide_loc_info_copy(OpenAPI_provide_loc_info_t *dst, OpenAPI_provide_loc_info_t *src)
{
    cJSON *item = NULL;
    char *content = NULL;

    ogs_assert(src);
    item = OpenAPI_provide_loc_info_convertToJSON(src);
    if (!item) {
        ogs_error("OpenAPI_provide_loc_info_convertToJSON() failed");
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

    OpenAPI_provide_loc_info_free(dst);
    dst = OpenAPI_provide_loc_info_parseFromJSON(item);
    cJSON_Delete(item);

    return dst;
}

