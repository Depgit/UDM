/*

AUTHOR : VIJAY KUMAR (5898)
DATE : 19 DEC 2024

*/


#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "_5_gs_user_state_any_of.h"

char* OpenAPI__5_gs_user_state_any_of_ToString(OpenAPI__5_gs_user_state_any_of_e _5_gs_user_state_any_of)
{
    const char *_5_gs_user_state_any_ofArray[] =  { "NULL", "DEREGISTERED", "CONNECTED_NOT_REACHABLE_FOR_PAGING", "CONNECTED_REACHABLE_FOR_PAGING", "NOT_PROVIDED_FROM_AMF" };
    size_t sizeofArray = sizeof(_5_gs_user_state_any_ofArray) / sizeof(_5_gs_user_state_any_ofArray[0]);
    if (_5_gs_user_state_any_of < sizeofArray)
        return (char *)_5_gs_user_state_any_ofArray[_5_gs_user_state_any_of];
    else
        return (char *)"Unknown";
}

OpenAPI__5_gs_user_state_any_of_e OpenAPI__5_gs_user_state_any_of_FromString(char* _5_gs_user_state_any_of)
{
    int stringToReturn = 0;
    const char *_5_gs_user_state_any_ofArray[] =  { "NULL", "DEREGISTERED", "CONNECTED_NOT_REACHABLE_FOR_PAGING", "CONNECTED_REACHABLE_FOR_PAGING", "NOT_PROVIDED_FROM_AMF" };
    size_t sizeofArray = sizeof(_5_gs_user_state_any_ofArray) / sizeof(_5_gs_user_state_any_ofArray[0]);
    while (stringToReturn < sizeofArray) {
        if (strcmp(_5_gs_user_state_any_of, _5_gs_user_state_any_ofArray[stringToReturn]) == 0) {
            return stringToReturn;
        }
        stringToReturn++;
    }
    return 0;
}

