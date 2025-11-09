/*

AUTHOR : VIJAY KUMAR (5898)
DATE : 19 DEC 2024

*/

/*
 * provide_loc_info.h
 *
 * 
 */

#ifndef _OpenAPI_provide_loc_info_H_
#define _OpenAPI_provide_loc_info_H_

#include <string.h>
#include "../external/cJSON.h"
#include "../include/list.h"
#include "../include/keyValuePair.h"
#include "../include/binary.h"
#include "geographic_area.h"
#include "guami.h"
#include "rat_type.h"
#include "user_location.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct OpenAPI_provide_loc_info_s OpenAPI_provide_loc_info_t;
typedef struct OpenAPI_provide_loc_info_s {
    bool is_current_loc;
    int current_loc;
    struct OpenAPI_user_location_s *location;
    struct OpenAPI_user_location_s *additional_location;
    struct OpenAPI_geographic_area_s *geo_info;
    bool is_location_age;
    int location_age;
    OpenAPI_rat_type_e rat_type;
    char *timezone;
    char *supported_features;
    struct OpenAPI_guami_s *old_guami;
} OpenAPI_provide_loc_info_t;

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
);
void OpenAPI_provide_loc_info_free(OpenAPI_provide_loc_info_t *provide_loc_info);
OpenAPI_provide_loc_info_t *OpenAPI_provide_loc_info_parseFromJSON(cJSON *provide_loc_infoJSON);
cJSON *OpenAPI_provide_loc_info_convertToJSON(OpenAPI_provide_loc_info_t *provide_loc_info);
OpenAPI_provide_loc_info_t *OpenAPI_provide_loc_info_copy(OpenAPI_provide_loc_info_t *dst, OpenAPI_provide_loc_info_t *src);

#ifdef __cplusplus
}
#endif

#endif /* _OpenAPI_provide_loc_info_H_ */

