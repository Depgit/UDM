//Radhika
/* send_cdr.h
 *
 * Includes openAPI structures for sending CDR over http
 */

#ifndef _OpenAPI_cdr_H_
#define _OpenAPI_cdr_H_

#include <string.h>
#include "../external/cJSON.h"
#include "../include/list.h"
#include "../include/keyValuePair.h"
#include "../include/binary.h"
#include "ebi_arp_mapping.h"
#include "ho_state.h"
#include "n2_sm_info_type.h"
#include "ref_to_binary_data.h"
#include "snssai.h"
#include "up_cnx_state.h"
#include "../../../core/ogs-core.h"
#include <time.h>
#include <arpa/inet.h>
#include <inttypes.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct OpenAPI_cdr_s OpenAPI_cdr_t;
typedef struct OpenAPI_cdr_s {
    char *supi;
    char *msisdn;
//    uint8_t msisdn[OGS_MAX_MSISDN_LEN];
//    uint8_t msisdn[15];
//    int msisdn_len;
    char ue_ip[INET_ADDRSTRLEN];
//    char dnn[OGS_MAX_DNN_LEN+1];
    char *dnn;
    uint64_t total_volume;
    int64_t duration;
    struct tm *start_time;
    struct tm *end_time;
    uint8_t qfi;
}OpenAPI_cdr_t;


//function to convert scr data to json

cJSON *openAPI_convert_cdr_struct_to_json(OpenAPI_cdr_t *cdr);

#ifdef __cplusplus
}
#endif

#endif /* _OpenAPI_cdr_ */


//Radhika
