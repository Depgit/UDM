/*
 * n7_qos_monitoring_report.h
 *
 * Contains reporting information on QoS monitoring.
 */

#ifndef _OpenAPI_n7_qos_monitoring_report_H_
#define _OpenAPI_n7_qos_monitoring_report_H_

#include <string.h>
#include "../external/cJSON.h"
#include "../include/list.h"
#include "../include/keyValuePair.h"
#include "../include/binary.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct OpenAPI_n7_qos_monitoring_report_s OpenAPI_n7_qos_monitoring_report_t;
typedef struct OpenAPI_n7_qos_monitoring_report_s {
    OpenAPI_list_t *ref_pcc_rule_ids;
    OpenAPI_list_t *ul_delays;
    OpenAPI_list_t *dl_delays;
    OpenAPI_list_t *rt_delays;
} OpenAPI_n7_qos_monitoring_report_t;

OpenAPI_n7_qos_monitoring_report_t *OpenAPI_n7_qos_monitoring_report_create(
    OpenAPI_list_t *ref_pcc_rule_ids,
    OpenAPI_list_t *ul_delays,
    OpenAPI_list_t *dl_delays,
    OpenAPI_list_t *rt_delays
);
void OpenAPI_n7_qos_monitoring_report_free(OpenAPI_n7_qos_monitoring_report_t *n7_qos_monitoring_report);
OpenAPI_n7_qos_monitoring_report_t *OpenAPI_n7_qos_monitoring_report_parseFromJSON(cJSON *n7_qos_monitoring_reportJSON);
cJSON *OpenAPI_n7_qos_monitoring_report_convertToJSON(OpenAPI_n7_qos_monitoring_report_t *n7_qos_monitoring_report);
OpenAPI_n7_qos_monitoring_report_t *OpenAPI_n7_qos_monitoring_report_copy(OpenAPI_n7_qos_monitoring_report_t *dst, OpenAPI_n7_qos_monitoring_report_t *src);

#ifdef __cplusplus
}
#endif

#endif /* _OpenAPI_n7_qos_monitoring_report_H_ */

