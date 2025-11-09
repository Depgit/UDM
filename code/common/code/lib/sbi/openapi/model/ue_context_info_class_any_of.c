
/*

AUTHOR : VIJAY KUMAR (5898)
DATE : 19 DEC 2024

*/

#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "ue_context_info_class_any_of.h"

char* OpenAPI_ue_context_info_class_any_of_ToString(OpenAPI_ue_context_info_class_any_of_e ue_context_info_class_any_of)
{
    const char *ue_context_info_class_any_ofArray[] =  { "NULL", "TADS" };
    size_t sizeofArray = sizeof(ue_context_info_class_any_ofArray) / sizeof(ue_context_info_class_any_ofArray[0]);
    if (ue_context_info_class_any_of < sizeofArray)
        return (char *)ue_context_info_class_any_ofArray[ue_context_info_class_any_of];
    else
        return (char *)"Unknown";
}

OpenAPI_ue_context_info_class_any_of_e OpenAPI_ue_context_info_class_any_of_FromString(char* ue_context_info_class_any_of)
{
    int stringToReturn = 0;
    const char *ue_context_info_class_any_ofArray[] =  { "NULL", "TADS" };
    size_t sizeofArray = sizeof(ue_context_info_class_any_ofArray) / sizeof(ue_context_info_class_any_ofArray[0]);
    while (stringToReturn < sizeofArray) {
        if (strcmp(ue_context_info_class_any_of, ue_context_info_class_any_ofArray[stringToReturn]) == 0) {
            return stringToReturn;
        }
        stringToReturn++;
    }
    return 0;
}

