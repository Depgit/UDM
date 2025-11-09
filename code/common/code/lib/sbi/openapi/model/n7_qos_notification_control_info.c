
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "n7_qos_notification_control_info.h"

OpenAPI_n7_qos_notification_control_info_t *OpenAPI_n7_qos_notification_control_info_create(
    OpenAPI_list_t *ref_pcc_rule_ids,
    OpenAPI_qos_notif_type_e notif_type,
    bool is_cont_ver,
    int cont_ver,
    char *alt_qos_param_id
)
{
    OpenAPI_n7_qos_notification_control_info_t *n7_qos_notification_control_info_local_var = ogs_malloc(sizeof(OpenAPI_n7_qos_notification_control_info_t));
    ogs_assert(n7_qos_notification_control_info_local_var);

    n7_qos_notification_control_info_local_var->ref_pcc_rule_ids = ref_pcc_rule_ids;
    n7_qos_notification_control_info_local_var->notif_type = notif_type;
    n7_qos_notification_control_info_local_var->is_cont_ver = is_cont_ver;
    n7_qos_notification_control_info_local_var->cont_ver = cont_ver;
    n7_qos_notification_control_info_local_var->alt_qos_param_id = alt_qos_param_id;

    return n7_qos_notification_control_info_local_var;
}

void OpenAPI_n7_qos_notification_control_info_free(OpenAPI_n7_qos_notification_control_info_t *n7_qos_notification_control_info)
{
    OpenAPI_lnode_t *node = NULL;

    if (NULL == n7_qos_notification_control_info) {
        return;
    }
    if (n7_qos_notification_control_info->ref_pcc_rule_ids) {
        OpenAPI_list_for_each(n7_qos_notification_control_info->ref_pcc_rule_ids, node) {
            ogs_free(node->data);
        }
        OpenAPI_list_free(n7_qos_notification_control_info->ref_pcc_rule_ids);
        n7_qos_notification_control_info->ref_pcc_rule_ids = NULL;
    }
    if (n7_qos_notification_control_info->alt_qos_param_id) {
        ogs_free(n7_qos_notification_control_info->alt_qos_param_id);
        n7_qos_notification_control_info->alt_qos_param_id = NULL;
    }
    ogs_free(n7_qos_notification_control_info);
}

cJSON *OpenAPI_n7_qos_notification_control_info_convertToJSON(OpenAPI_n7_qos_notification_control_info_t *n7_qos_notification_control_info)
{
    cJSON *item = NULL;
    OpenAPI_lnode_t *node = NULL;

    if (n7_qos_notification_control_info == NULL) {
        ogs_error("OpenAPI_n7_qos_notification_control_info_convertToJSON() failed [N7QosNotificationControlInfo]");
        return NULL;
    }

    item = cJSON_CreateObject();
    if (!n7_qos_notification_control_info->ref_pcc_rule_ids) {
        ogs_error("OpenAPI_n7_qos_notification_control_info_convertToJSON() failed [ref_pcc_rule_ids]");
        return NULL;
    }
    cJSON *ref_pcc_rule_idsList = cJSON_AddArrayToObject(item, "refPccRuleIds");
    if (ref_pcc_rule_idsList == NULL) {
        ogs_error("OpenAPI_n7_qos_notification_control_info_convertToJSON() failed [ref_pcc_rule_ids]");
        goto end;
    }
    OpenAPI_list_for_each(n7_qos_notification_control_info->ref_pcc_rule_ids, node) {
        if (cJSON_AddStringToObject(ref_pcc_rule_idsList, "", (char*)node->data) == NULL) {
            ogs_error("OpenAPI_n7_qos_notification_control_info_convertToJSON() failed [ref_pcc_rule_ids]");
            goto end;
        }
    }

    if (n7_qos_notification_control_info->notif_type == OpenAPI_qos_notif_type_NULL) {
        ogs_error("OpenAPI_n7_qos_notification_control_info_convertToJSON() failed [notif_type]");
        return NULL;
    }
    if (cJSON_AddStringToObject(item, "notifType", OpenAPI_qos_notif_type_ToString(n7_qos_notification_control_info->notif_type)) == NULL) {
        ogs_error("OpenAPI_n7_qos_notification_control_info_convertToJSON() failed [notif_type]");
        goto end;
    }

    if (n7_qos_notification_control_info->is_cont_ver) {
    if (cJSON_AddNumberToObject(item, "contVer", n7_qos_notification_control_info->cont_ver) == NULL) {
        ogs_error("OpenAPI_n7_qos_notification_control_info_convertToJSON() failed [cont_ver]");
        goto end;
    }
    }

    if (n7_qos_notification_control_info->alt_qos_param_id) {
    if (cJSON_AddStringToObject(item, "altQosParamId", n7_qos_notification_control_info->alt_qos_param_id) == NULL) {
        ogs_error("OpenAPI_n7_qos_notification_control_info_convertToJSON() failed [alt_qos_param_id]");
        goto end;
    }
    }

end:
    return item;
}

OpenAPI_n7_qos_notification_control_info_t *OpenAPI_n7_qos_notification_control_info_parseFromJSON(cJSON *n7_qos_notification_control_infoJSON)
{
    OpenAPI_n7_qos_notification_control_info_t *n7_qos_notification_control_info_local_var = NULL;
    OpenAPI_lnode_t *node = NULL;
    cJSON *ref_pcc_rule_ids = NULL;
    OpenAPI_list_t *ref_pcc_rule_idsList = NULL;
    cJSON *notif_type = NULL;
    OpenAPI_qos_notif_type_e notif_typeVariable = 0;
    cJSON *cont_ver = NULL;
    cJSON *alt_qos_param_id = NULL;
    ref_pcc_rule_ids = cJSON_GetObjectItemCaseSensitive(n7_qos_notification_control_infoJSON, "refPccRuleIds");
    if (!ref_pcc_rule_ids) {
        ogs_error("OpenAPI_n7_qos_notification_control_info_parseFromJSON() failed [ref_pcc_rule_ids]");
        goto end;
    }
        cJSON *ref_pcc_rule_ids_local = NULL;
        if (!cJSON_IsArray(ref_pcc_rule_ids)) {
            ogs_error("OpenAPI_n7_qos_notification_control_info_parseFromJSON() failed [ref_pcc_rule_ids]");
            goto end;
        }

        ref_pcc_rule_idsList = OpenAPI_list_create();

        cJSON_ArrayForEach(ref_pcc_rule_ids_local, ref_pcc_rule_ids) {
            double *localDouble = NULL;
            int *localInt = NULL;
            if (!cJSON_IsString(ref_pcc_rule_ids_local)) {
                ogs_error("OpenAPI_n7_qos_notification_control_info_parseFromJSON() failed [ref_pcc_rule_ids]");
                goto end;
            }
            OpenAPI_list_add(ref_pcc_rule_idsList, ogs_strdup(ref_pcc_rule_ids_local->valuestring));
        }

    notif_type = cJSON_GetObjectItemCaseSensitive(n7_qos_notification_control_infoJSON, "notifType");
    if (!notif_type) {
        ogs_error("OpenAPI_n7_qos_notification_control_info_parseFromJSON() failed [notif_type]");
        goto end;
    }
    if (!cJSON_IsString(notif_type)) {
        ogs_error("OpenAPI_n7_qos_notification_control_info_parseFromJSON() failed [notif_type]");
        goto end;
    }
    notif_typeVariable = OpenAPI_qos_notif_type_FromString(notif_type->valuestring);

    cont_ver = cJSON_GetObjectItemCaseSensitive(n7_qos_notification_control_infoJSON, "contVer");
    if (cont_ver) {
    if (!cJSON_IsNumber(cont_ver)) {
        ogs_error("OpenAPI_n7_qos_notification_control_info_parseFromJSON() failed [cont_ver]");
        goto end;
    }
    }

    alt_qos_param_id = cJSON_GetObjectItemCaseSensitive(n7_qos_notification_control_infoJSON, "altQosParamId");
    if (alt_qos_param_id) {
    if (!cJSON_IsString(alt_qos_param_id) && !cJSON_IsNull(alt_qos_param_id)) {
        ogs_error("OpenAPI_n7_qos_notification_control_info_parseFromJSON() failed [alt_qos_param_id]");
        goto end;
    }
    }

    n7_qos_notification_control_info_local_var = OpenAPI_n7_qos_notification_control_info_create (
        ref_pcc_rule_idsList,
        notif_typeVariable,
        cont_ver ? true : false,
        cont_ver ? cont_ver->valuedouble : 0,
        alt_qos_param_id && !cJSON_IsNull(alt_qos_param_id) ? ogs_strdup(alt_qos_param_id->valuestring) : NULL
    );

    return n7_qos_notification_control_info_local_var;
end:
    if (ref_pcc_rule_idsList) {
        OpenAPI_list_for_each(ref_pcc_rule_idsList, node) {
            ogs_free(node->data);
        }
        OpenAPI_list_free(ref_pcc_rule_idsList);
        ref_pcc_rule_idsList = NULL;
    }
    return NULL;
}

OpenAPI_n7_qos_notification_control_info_t *OpenAPI_n7_qos_notification_control_info_copy(OpenAPI_n7_qos_notification_control_info_t *dst, OpenAPI_n7_qos_notification_control_info_t *src)
{
    cJSON *item = NULL;
    char *content = NULL;

    ogs_assert(src);
    item = OpenAPI_n7_qos_notification_control_info_convertToJSON(src);
    if (!item) {
        ogs_error("OpenAPI_n7_qos_notification_control_info_convertToJSON() failed");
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

    OpenAPI_n7_qos_notification_control_info_free(dst);
    dst = OpenAPI_n7_qos_notification_control_info_parseFromJSON(item);
    cJSON_Delete(item);

    return dst;
}

