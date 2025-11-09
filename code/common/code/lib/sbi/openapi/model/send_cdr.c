//Radhika

#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "send_cdr.h"
#include <inttypes.h>
#include <stdint.h>


cJSON *openAPI_convert_cdr_struct_to_json(OpenAPI_cdr_t *cdr){

	//printf("reaches openAPI_convert_cdr_struct_to_json which converts response to json");

        cJSON *item = NULL;
        OpenAPI_lnode_t *node = NULL;

        if(cdr == NULL){
                ogs_error("openAPI_convert_cdr_struct_to_json() failed : cdr is NULL");
                return NULL;
        }

        item = cJSON_CreateObject();
        if(cdr->supi){
                if(cJSON_AddStringToObject(item, "SUPI", (char*)cdr->supi) == NULL){
                        ogs_error("openAPI_convert_cdr_struct_to_json() failed [SUPI]");
                        goto end;
                }
        }


        if(cdr->supi){
                if(cJSON_AddStringToObject(item, "MSISDN", (char*)cdr->msisdn) == NULL){
                        ogs_error("openAPI_convert_cdr_struct_to_json() failed [SUPI]");
                        goto end;
                }
        }


        if(cdr->ue_ip){
                if(cJSON_AddStringToObject(item, "UE IP", (char*)cdr->ue_ip) == NULL){
                        ogs_error("openAPI_convert_cdr_struct_to_json() failed [UE IP]");
                        goto end;
                }
        }

        if(cdr->dnn){
                if(cJSON_AddStringToObject(item, "DNN", (char*)cdr->dnn) == NULL){
                        ogs_error("openAPI_convert_cdr_struct_to_json() failed [DNN]");
                        goto end;
                }
        }

        printf("\n\n\n total_volume : %"PRIu64 "\n\n", cdr->total_volume);

        char total_volume[21];
        sprintf(total_volume,"%" PRId64 "",cdr->total_volume);
        if(cdr->total_volume){
                if(cJSON_AddStringToObject(item, "Total Volume", (char*)total_volume) == NULL){
                        ogs_error("openAPI_convert_cdr_struct_to_json() failed [total_volume]");
                        goto end;
                }
        }


        if(cdr->duration){
                char duration[21];
                sprintf(duration,"%" PRId64 "",cdr->duration);
                if(cJSON_AddStringToObject(item, "Duration", (char*)duration) == NULL){
                        ogs_error("openAPI_convert_cdr_struct_to_json() failed [duration]");
                        goto end;
                }
        }


        if(cdr->start_time){
                char start_time[80];
                //strftime(start_time, sizeof(start_time), "%s", cdr->start_time);
                sprintf(start_time, "%02d/%02d/%02d %02d:%02d:%02d", cdr->start_time->tm_mday,cdr->start_time->tm_mon + 1,cdr->start_time->tm_year + 1900 ,cdr->start_time->tm_hour, cdr->start_time->tm_min, cdr->start_time->tm_sec);
                if(cJSON_AddStringToObject(item, "Start Time", (char*)start_time) == NULL){
                        ogs_error("openAPI_convert_cdr_struct_to_json() failed [duration]");
                        goto end;
                }
        }


	if(cdr->end_time){
                char end_time[80];
                //strftime(end_time, sizeof(end_time), "%s", cdr->end_time);
                sprintf(end_time, "%02d/%02d/%02d %02d:%02d:%02d", cdr->end_time->tm_mday,cdr->end_time->tm_mon + 1,cdr->end_time->tm_year + 1900, cdr->end_time->tm_hour, cdr->end_time->tm_min, cdr->end_time->tm_sec);
                if(cJSON_AddStringToObject(item, "End Time", (char*)end_time) == NULL){
                        ogs_error("openAPI_convert_cdr_struct_to_json() failed [duration]");
                        goto end;
                }
        }

        char str[16];
        sprintf(str, "%u", cdr->qfi);
        if(cdr->qfi){
                if(cJSON_AddStringToObject(item, "QFI", (char*)str) == NULL){
                        ogs_error("openAPI_convert_cdr_struct_to_json() failed [duration]");
                        goto end;
                }
        }


	/*
        str = NULL;
        sprintf(str, "0x%016" PRIx64, (uint64_t)cdr->total_volume);

        if(cdr->total_volume){
                if(cJSON_AddStringToObject(item, "total_volume", (char*)str) == NULL){
                        ogs_error("openAPI_convert_cdr_struct_to_json() failed [total_volume]");
                        goto end;
                }
        }

        str = NULL;
        sprintf(str, "0x%016" PRIx64, (long)cdr->duration);
        if(cdr->duration){
                if(cJSON_AddStringToObject(item, "duration", (char*)str) == NULL){
                        ogs_error("openAPI_convert_cdr_struct_to_json() failed [duration]");
                        goto end;
                }
        }
*/

end:
        return item;
}

