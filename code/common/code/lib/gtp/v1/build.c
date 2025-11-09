

#include "ogs-gtp.h"

ogs_pkbuf_t *ogs_gtp1_build_echo_request(uint8_t type)
{
    ogs_gtp1_message_t gtp1_message;

    memset(&gtp1_message, 0, sizeof(ogs_gtp1_message_t));

    gtp1_message.h.type = type;
    return ogs_gtp1_build_msg(&gtp1_message);
}

ogs_pkbuf_t *ogs_gtp1_build_echo_response(
        uint8_t type, uint8_t recovery)
{
    ogs_gtp1_message_t gtp1_message;
    ogs_gtp1_echo_response_t *rsp = NULL;

    rsp = &gtp1_message.echo_response;
    memset(&gtp1_message, 0, sizeof(ogs_gtp1_message_t));

    rsp->recovery.presence = 1;
    rsp->recovery.u8 = recovery;

    gtp1_message.h.type = type;
    return ogs_gtp1_build_msg(&gtp1_message);
}
