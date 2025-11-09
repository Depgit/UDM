

#if !defined(OGS_CORE_INSIDE) && !defined(OGS_CORE_COMPILATION)
#error "This header cannot be included directly."
#endif

#ifndef OGS_UUID_H
#define OGS_UUID_H

#ifdef __cplusplus
extern "C" {
#endif

#define OGS_UUID_FORMATTED_LENGTH 36

typedef struct {
    unsigned char data[16]; /**< the actual UUID */
} ogs_uuid_t;

void ogs_uuid_get(ogs_uuid_t *uuid);
void ogs_uuid_format(char *buffer, const ogs_uuid_t *uuid);
int ogs_uuid_parse(ogs_uuid_t *uuid, const char *uuid_str);

#ifdef __cplusplus
}
#endif

#endif /* OGS_UUID_H */
