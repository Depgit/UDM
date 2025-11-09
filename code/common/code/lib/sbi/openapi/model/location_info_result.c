/*

AUTHOR : VIJAY KUMAR (5898)
DATE : 19 DEC 2024

*/


#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "location_info_result.h"

OpenAPI_location_info_result_t *OpenAPI_location_info_result_create(
    OpenAPI_plmn_id_t *v_plmn_id,
    char *amf_instance_id,
    char *smsf_instance_id,
    OpenAPI_ncgi_t *ncgi,
    OpenAPI_ecgi_t *ecgi,
    OpenAPI_tai_t *tai,
    bool is_current_loc,
    int current_loc,
    OpenAPI_geographic_area_t *geo_info,
    bool is_location_age,
    int location_age,
    OpenAPI_rat_type_e rat_type,
    char *timezone,
    char *supported_features
)
{
    OpenAPI_location_info_result_t *location_info_result_local_var = ogs_malloc(sizeof(OpenAPI_location_info_result_t));
    ogs_assert(location_info_result_local_var);

    location_info_result_local_var->v_plmn_id = v_plmn_id;
    location_info_result_local_var->amf_instance_id = amf_instance_id;
    location_info_result_local_var->smsf_instance_id = smsf_instance_id;
    location_info_result_local_var->ncgi = ncgi;
    location_info_result_local_var->ecgi = ecgi;
    location_info_result_local_var->tai = tai;
    location_info_result_local_var->is_current_loc = is_current_loc;
    location_info_result_local_var->current_loc = current_loc;
    location_info_result_local_var->geo_info = geo_info;
    location_info_result_local_var->is_location_age = is_location_age;
    location_info_result_local_var->location_age = location_age;
    location_info_result_local_var->rat_type = rat_type;
    location_info_result_local_var->timezone = timezone;
    location_info_result_local_var->supported_features = supported_features;

    return location_info_result_local_var;
}

void OpenAPI_location_info_result_free(OpenAPI_location_info_result_t *location_info_result)
{
    OpenAPI_lnode_t *node = NULL;

    if (NULL == location_info_result) {
        return;
    }
    if (location_info_result->v_plmn_id) {
        OpenAPI_plmn_id_free(location_info_result->v_plmn_id);
        location_info_result->v_plmn_id = NULL;
    }
    if (location_info_result->amf_instance_id) {
        ogs_free(location_info_result->amf_instance_id);
        location_info_result->amf_instance_id = NULL;
    }
    if (location_info_result->smsf_instance_id) {
        ogs_free(location_info_result->smsf_instance_id);
        location_info_result->smsf_instance_id = NULL;
    }
    if (location_info_result->ncgi) {
        OpenAPI_ncgi_free(location_info_result->ncgi);
        location_info_result->ncgi = NULL;
    }
    if (location_info_result->ecgi) {
        OpenAPI_ecgi_free(location_info_result->ecgi);
        location_info_result->ecgi = NULL;
    }
    if (location_info_result->tai) {
        OpenAPI_tai_free(location_info_result->tai);
        location_info_result->tai = NULL;
    }
    if (location_info_result->geo_info) {
        OpenAPI_geographic_area_free(location_info_result->geo_info);
        location_info_result->geo_info = NULL;
    }
    if (location_info_result->timezone) {
        ogs_free(location_info_result->timezone);
        location_info_result->timezone = NULL;
    }
    if (location_info_result->supported_features) {
        ogs_free(location_info_result->supported_features);
        location_info_result->supported_features = NULL;
    }
    ogs_free(location_info_result);
}

cJSON *OpenAPI_location_info_result_convertToJSON(OpenAPI_location_info_result_t *location_info_result)
{
    cJSON *item = NULL;
    OpenAPI_lnode_t *node = NULL;

    if (location_info_result == NULL) {
        ogs_error("OpenAPI_location_info_result_convertToJSON() failed [LocationInfoResult]");
        return NULL;
    }

    item = cJSON_CreateObject();
    if (location_info_result->v_plmn_id) {
    cJSON *v_plmn_id_local_JSON = OpenAPI_plmn_id_convertToJSON(location_info_result->v_plmn_id);
    if (v_plmn_id_local_JSON == NULL) {
        ogs_error("OpenAPI_location_info_result_convertToJSON() failed [v_plmn_id]");
        goto end;
    }
    cJSON_AddItemToObject(item, "vPlmnId", v_plmn_id_local_JSON);
    if (item->child == NULL) {
        ogs_error("OpenAPI_location_info_result_convertToJSON() failed [v_plmn_id]");
        goto end;
    }
    }
    if (location_info_result->amf_instance_id) {
    if (cJSON_AddStringToObject(item, "amfInstanceId", location_info_result->amf_instance_id) == NULL) {
        ogs_error("OpenAPI_location_info_result_convertToJSON() failed [amf_instance_id]");
        goto end;
    }
    }
    if (location_info_result->smsf_instance_id) {
    if (cJSON_AddStringToObject(item, "smsfInstanceId", location_info_result->smsf_instance_id) == NULL) {
        ogs_error("OpenAPI_location_info_result_convertToJSON() failed [smsf_instance_id]");
        goto end;
    }
    }
    if (location_info_result->ncgi) {
    cJSON *ncgi_local_JSON = OpenAPI_ncgi_convertToJSON(location_info_result->ncgi);
    if (ncgi_local_JSON == NULL) {
        ogs_error("OpenAPI_location_info_result_convertToJSON() failed [ncgi]");
        goto end;
    }
    cJSON_AddItemToObject(item, "ncgi", ncgi_local_JSON);
    if (item->child == NULL) {
        ogs_error("OpenAPI_location_info_result_convertToJSON() failed [ncgi]");
        goto end;
    }
    }
    if (location_info_result->ecgi) {
    cJSON *ecgi_local_JSON = OpenAPI_ecgi_convertToJSON(location_info_result->ecgi);
    if (ecgi_local_JSON == NULL) {
        ogs_error("OpenAPI_location_info_result_convertToJSON() failed [ecgi]");
        goto end;
    }
    cJSON_AddItemToObject(item, "ecgi", ecgi_local_JSON);
    if (item->child == NULL) {
        ogs_error("OpenAPI_location_info_result_convertToJSON() failed [ecgi]");
        goto end;
    }
    }
    if (location_info_result->tai) {
    cJSON *tai_local_JSON = OpenAPI_tai_convertToJSON(location_info_result->tai);
    if (tai_local_JSON == NULL) {
        ogs_error("OpenAPI_location_info_result_convertToJSON() failed [tai]");
        goto end;
    }
    cJSON_AddItemToObject(item, "tai", tai_local_JSON);
    if (item->child == NULL) {
        ogs_error("OpenAPI_location_info_result_convertToJSON() failed [tai]");
        goto end;
    }
    }

    if (location_info_result->is_current_loc) {
    if (cJSON_AddBoolToObject(item, "currentLoc", location_info_result->current_loc) == NULL) {
        ogs_error("OpenAPI_location_info_result_convertToJSON() failed [current_loc]");
        goto end;
    }
    }
    if (location_info_result->geo_info) {
    cJSON *geo_info_local_JSON = OpenAPI_geographic_area_convertToJSON(location_info_result->geo_info);
    if (geo_info_local_JSON == NULL) {
        ogs_error("OpenAPI_location_info_result_convertToJSON() failed [geo_info]");
        goto end;
    }
    cJSON_AddItemToObject(item, "geoInfo", geo_info_local_JSON);
    if (item->child == NULL) {
        ogs_error("OpenAPI_location_info_result_convertToJSON() failed [geo_info]");
        goto end;
    }
    }

    if (location_info_result->is_location_age) {
    if (cJSON_AddNumberToObject(item, "locationAge", location_info_result->location_age) == NULL) {
        ogs_error("OpenAPI_location_info_result_convertToJSON() failed [location_age]");
        goto end;
    }
    }

    if (location_info_result->rat_type != OpenAPI_rat_type_NULL) {
    if (cJSON_AddStringToObject(item, "ratType", OpenAPI_rat_type_ToString(location_info_result->rat_type)) == NULL) {
        ogs_error("OpenAPI_location_info_result_convertToJSON() failed [rat_type]");
        goto end;
    }
    }

    if (location_info_result->timezone) {
    if (cJSON_AddStringToObject(item, "timezone", location_info_result->timezone) == NULL) {
        ogs_error("OpenAPI_location_info_result_convertToJSON() failed [timezone]");
        goto end;
    }
    }

    if (location_info_result->supported_features) {
    if (cJSON_AddStringToObject(item, "supportedFeatures", location_info_result->supported_features) == NULL) {
        ogs_error("OpenAPI_location_info_result_convertToJSON() failed [supported_features]");
        goto end;
    }
    }

end:
    return item;
}

OpenAPI_location_info_result_t *OpenAPI_location_info_result_parseFromJSON(cJSON *location_info_resultJSON)
{
    OpenAPI_location_info_result_t *location_info_result_local_var = NULL;
    OpenAPI_lnode_t *node = NULL;
    cJSON *v_plmn_id = NULL;
    OpenAPI_plmn_id_t *v_plmn_id_local_nonprim = NULL;
    cJSON *amf_instance_id = NULL;
    cJSON *smsf_instance_id = NULL;
    cJSON *ncgi = NULL;
    OpenAPI_ncgi_t *ncgi_local_nonprim = NULL;
    cJSON *ecgi = NULL;
    OpenAPI_ecgi_t *ecgi_local_nonprim = NULL;
    cJSON *tai = NULL;
    OpenAPI_tai_t *tai_local_nonprim = NULL;
    cJSON *current_loc = NULL;
    cJSON *geo_info = NULL;
    OpenAPI_geographic_area_t *geo_info_local_nonprim = NULL;
    cJSON *location_age = NULL;
    cJSON *rat_type = NULL;
    OpenAPI_rat_type_e rat_typeVariable = 0;
    cJSON *timezone = NULL;
    cJSON *supported_features = NULL;

    printf("\n\n Entered OpenAPI_location_info_result_parseFromJSON \n\n");

    v_plmn_id = cJSON_GetObjectItemCaseSensitive(location_info_resultJSON, "vPlmnId");
    if (v_plmn_id) {
    v_plmn_id_local_nonprim = OpenAPI_plmn_id_parseFromJSON(v_plmn_id);
    if (!v_plmn_id_local_nonprim) {
        ogs_error("OpenAPI_plmn_id_parseFromJSON failed [v_plmn_id]");
        goto end;
    }
    }

    printf("\n\n before amf_instance_id  \n\n");

    amf_instance_id = cJSON_GetObjectItemCaseSensitive(location_info_resultJSON, "amfInstanceId");
    if (amf_instance_id) {
    if (!cJSON_IsString(amf_instance_id) && !cJSON_IsNull(amf_instance_id)) {
        ogs_error("OpenAPI_location_info_result_parseFromJSON() failed [amf_instance_id]");
        goto end;
    }
    }

    printf("\n\n after amf_instance_id  \n\n");
    
    smsf_instance_id = cJSON_GetObjectItemCaseSensitive(location_info_resultJSON, "smsfInstanceId");
    if (smsf_instance_id) {
    if (!cJSON_IsString(smsf_instance_id) && !cJSON_IsNull(smsf_instance_id)) {
        ogs_error("OpenAPI_location_info_result_parseFromJSON() failed [smsf_instance_id]");
        goto end;
    }
    }

    ncgi = cJSON_GetObjectItemCaseSensitive(location_info_resultJSON, "ncgi");
    if (ncgi) {
    ncgi_local_nonprim = OpenAPI_ncgi_parseFromJSON(ncgi);
    if (!ncgi_local_nonprim) {
        ogs_error("OpenAPI_ncgi_parseFromJSON failed [ncgi]");
        goto end;
    }
    }

    ecgi = cJSON_GetObjectItemCaseSensitive(location_info_resultJSON, "ecgi");
    if (ecgi) {
    ecgi_local_nonprim = OpenAPI_ecgi_parseFromJSON(ecgi);
    if (!ecgi_local_nonprim) {
        ogs_error("OpenAPI_ecgi_parseFromJSON failed [ecgi]");
        goto end;
    }
    }

    tai = cJSON_GetObjectItemCaseSensitive(location_info_resultJSON, "tai");
    if (tai) {
    tai_local_nonprim = OpenAPI_tai_parseFromJSON(tai);
    if (!tai_local_nonprim) {
        ogs_error("OpenAPI_tai_parseFromJSON failed [tai]");
        goto end;
    }
    }

    current_loc = cJSON_GetObjectItemCaseSensitive(location_info_resultJSON, "currentLoc");
    if (current_loc) {
    if (!cJSON_IsBool(current_loc)) {
        ogs_error("OpenAPI_location_info_result_parseFromJSON() failed [current_loc]");
        goto end;
    }
    }

    geo_info = cJSON_GetObjectItemCaseSensitive(location_info_resultJSON, "geoInfo");
    if (geo_info) {
    geo_info_local_nonprim = OpenAPI_geographic_area_parseFromJSON(geo_info);
    if (!geo_info_local_nonprim) {
        ogs_error("OpenAPI_geographic_area_parseFromJSON failed [geo_info]");
        goto end;
    }
    }

    location_age = cJSON_GetObjectItemCaseSensitive(location_info_resultJSON, "locationAge");
    if (location_age) {
    if (!cJSON_IsNumber(location_age)) {
        ogs_error("OpenAPI_location_info_result_parseFromJSON() failed [location_age]");
        goto end;
    }
    }

    rat_type = cJSON_GetObjectItemCaseSensitive(location_info_resultJSON, "ratType");
    if (rat_type) {
    if (!cJSON_IsString(rat_type)) {
        ogs_error("OpenAPI_location_info_result_parseFromJSON() failed [rat_type]");
        goto end;
    }
    rat_typeVariable = OpenAPI_rat_type_FromString(rat_type->valuestring);
    }

    timezone = cJSON_GetObjectItemCaseSensitive(location_info_resultJSON, "timezone");
    if (timezone) {
    if (!cJSON_IsString(timezone) && !cJSON_IsNull(timezone)) {
        ogs_error("OpenAPI_location_info_result_parseFromJSON() failed [timezone]");
        goto end;
    }
    }

    supported_features = cJSON_GetObjectItemCaseSensitive(location_info_resultJSON, "supportedFeatures");
    if (supported_features) {
    if (!cJSON_IsString(supported_features) && !cJSON_IsNull(supported_features)) {
        ogs_error("OpenAPI_location_info_result_parseFromJSON() failed [supported_features]");
        goto end;
    }
    }

    location_info_result_local_var = OpenAPI_location_info_result_create (
        v_plmn_id ? v_plmn_id_local_nonprim : NULL,
        amf_instance_id && !cJSON_IsNull(amf_instance_id) ? ogs_strdup(amf_instance_id->valuestring) : NULL,
        smsf_instance_id && !cJSON_IsNull(smsf_instance_id) ? ogs_strdup(smsf_instance_id->valuestring) : NULL,
        ncgi ? ncgi_local_nonprim : NULL,
        ecgi ? ecgi_local_nonprim : NULL,
        tai ? tai_local_nonprim : NULL,
        current_loc ? true : false,
        current_loc ? current_loc->valueint : 0,
        geo_info ? geo_info_local_nonprim : NULL,
        location_age ? true : false,
        location_age ? location_age->valuedouble : 0,
        rat_type ? rat_typeVariable : 0,
        timezone && !cJSON_IsNull(timezone) ? ogs_strdup(timezone->valuestring) : NULL,
        supported_features && !cJSON_IsNull(supported_features) ? ogs_strdup(supported_features->valuestring) : NULL
    );

    return location_info_result_local_var;
end:
    if (v_plmn_id_local_nonprim) {
        OpenAPI_plmn_id_free(v_plmn_id_local_nonprim);
        v_plmn_id_local_nonprim = NULL;
    }
    if (ncgi_local_nonprim) {
        OpenAPI_ncgi_free(ncgi_local_nonprim);
        ncgi_local_nonprim = NULL;
    }
    if (ecgi_local_nonprim) {
        OpenAPI_ecgi_free(ecgi_local_nonprim);
        ecgi_local_nonprim = NULL;
    }
    if (tai_local_nonprim) {
        OpenAPI_tai_free(tai_local_nonprim);
        tai_local_nonprim = NULL;
    }
    if (geo_info_local_nonprim) {
        OpenAPI_geographic_area_free(geo_info_local_nonprim);
        geo_info_local_nonprim = NULL;
    }
    return NULL;
}

OpenAPI_location_info_result_t *OpenAPI_location_info_result_copy(OpenAPI_location_info_result_t *dst, OpenAPI_location_info_result_t *src)
{
    cJSON *item = NULL;
    char *content = NULL;

    ogs_assert(src);
    item = OpenAPI_location_info_result_convertToJSON(src);

    if (!item) {
        ogs_error("OpenAPI_location_info_result_convertToJSON() failed");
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

    OpenAPI_location_info_result_free(dst);

    dst = OpenAPI_location_info_result_parseFromJSON(item);

    cJSON_Delete(item);

    return dst;
}

