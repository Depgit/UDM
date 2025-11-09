

#ifndef OGS_ASN_MESSAGE_H
#define OGS_ASN_MESSAGE_H

#include "ogs-core.h"

#include "asn_internal.h"
#include "constr_TYPE.h"

#ifdef __cplusplus
extern "C" {
#endif

ogs_pkbuf_t *ogs_asn_encode(const asn_TYPE_descriptor_t *td, void *sptr);
int ogs_asn_decode(const asn_TYPE_descriptor_t *td,
        void *struct_ptr, size_t struct_size, ogs_pkbuf_t *pkbuf);
void ogs_asn_free(const asn_TYPE_descriptor_t *td, void *sptr);

#ifdef __cplusplus
}
#endif

#endif

