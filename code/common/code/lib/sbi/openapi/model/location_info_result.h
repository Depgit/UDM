/*

AUTHOR : VIJAY KUMAR (5898)
DATE : 19 DEC 2024

*/

/*
 * location_info_result.h
 *
 * Represents the requested location information.
 */

#ifndef _OpenAPI_location_info_result_H_
#define _OpenAPI_location_info_result_H_

#include <string.h>
#include "../external/cJSON.h"
#include "../include/list.h"
#include "../include/keyValuePair.h"
#include "../include/binary.h"
#include "ecgi.h"
#include "geographic_area.h"
#include "ncgi.h"
#include "plmn_id.h"
#include "rat_type.h"
#include "tai.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct OpenAPI_location_info_result_s OpenAPI_location_info_result_t;
typedef struct OpenAPI_location_info_result_s {
    struct OpenAPI_plmn_id_s *v_plmn_id;
    char *amf_instance_id;
    char *smsf_instance_id;
    struct OpenAPI_ncgi_s *ncgi;
    struct OpenAPI_ecgi_s *ecgi;
    struct OpenAPI_tai_s *tai;
    bool is_current_loc;
    int current_loc;
    struct OpenAPI_geographic_area_s *geo_info;
    bool is_location_age;
    int location_age;
    OpenAPI_rat_type_e rat_type;
    char *timezone;
    char *supported_features;
} OpenAPI_location_info_result_t;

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
);
void OpenAPI_location_info_result_free(OpenAPI_location_info_result_t *location_info_result);
OpenAPI_location_info_result_t *OpenAPI_location_info_result_parseFromJSON(cJSON *location_info_resultJSON);
cJSON *OpenAPI_location_info_result_convertToJSON(OpenAPI_location_info_result_t *location_info_result);
OpenAPI_location_info_result_t *OpenAPI_location_info_result_copy(OpenAPI_location_info_result_t *dst, OpenAPI_location_info_result_t *src);

#ifdef __cplusplus
}
#endif

#endif /* _OpenAPI_location_info_result_H_ */

