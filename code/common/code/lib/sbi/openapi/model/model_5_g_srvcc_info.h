/*

AUTHOR : VIJAY KUMAR (5898)
DATE : 19 DEC 2024

*/

/*
 * model_5_g_srvcc_info.h
 *
 * Represents 5G SRVCC information for a UE.
 */

#ifndef _OpenAPI_model_5_g_srvcc_info_H_
#define _OpenAPI_model_5_g_srvcc_info_H_

#include <string.h>
#include "../external/cJSON.h"
#include "../include/list.h"
#include "../include/keyValuePair.h"
#include "../include/binary.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct OpenAPI_model_5_g_srvcc_info_s OpenAPI_model_5_g_srvcc_info_t;
typedef struct OpenAPI_model_5_g_srvcc_info_s {
    int ue5_g_srvcc_capability;
    char *stn_sr;
    char *c_msisdn;
} OpenAPI_model_5_g_srvcc_info_t;

OpenAPI_model_5_g_srvcc_info_t *OpenAPI_model_5_g_srvcc_info_create(
    int ue5_g_srvcc_capability,
    char *stn_sr,
    char *c_msisdn
);
void OpenAPI_model_5_g_srvcc_info_free(OpenAPI_model_5_g_srvcc_info_t *model_5_g_srvcc_info);
OpenAPI_model_5_g_srvcc_info_t *OpenAPI_model_5_g_srvcc_info_parseFromJSON(cJSON *model_5_g_srvcc_infoJSON);
cJSON *OpenAPI_model_5_g_srvcc_info_convertToJSON(OpenAPI_model_5_g_srvcc_info_t *model_5_g_srvcc_info);
OpenAPI_model_5_g_srvcc_info_t *OpenAPI_model_5_g_srvcc_info_copy(OpenAPI_model_5_g_srvcc_info_t *dst, OpenAPI_model_5_g_srvcc_info_t *src);

#ifdef __cplusplus
}
#endif

#endif /* _OpenAPI_model_5_g_srvcc_info_H_ */

