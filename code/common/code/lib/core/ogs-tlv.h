

#if !defined(OGS_CORE_INSIDE) && !defined(OGS_CORE_COMPILATION)
#error "This header cannot be included directly."
#endif

#ifndef OGS_TLV_H
#define OGS_TLV_H

#ifdef __cplusplus
extern "C" {
#endif

#define OGS_TLV_MODE_T1_L1              1
#define OGS_TLV_MODE_T1_L2              2
#define OGS_TLV_MODE_T1_L2_I1           3
#define OGS_TLV_MODE_T2_L2              4
#define OGS_TLV_MODE_T1                 5

/* ogs_tlv_t struncture */

typedef struct ogs_tlv_s
{
    /* for tlv management */
    struct ogs_tlv_s *head;
    struct ogs_tlv_s *tail;  /* this is used only for head ogs_tlv_t */
    struct ogs_tlv_s *next;

    struct ogs_tlv_s *parent;
    struct ogs_tlv_s *embedded;

    /* tlv mode: defines exact meaning and (conditional) use of fields in next section */
    uint8_t mode;

    /* tlv basic element */
    uint32_t type;
    uint32_t length;
    uint8_t instance;
    void *value;

    /* can be needed in encoding ogs_tlv_t*/
    bool buff_allocated;
    uint32_t buff_len;
    unsigned char *buff_ptr;
    unsigned char *buff;
} ogs_tlv_t;

#define ogs_tlv_type(pTlv) pTlv->type
#define ogs_tlv_length(pTlv) pTlv->length
#define ogs_tlv_instance(pTlv) pTlv->instance
#define ogs_tlv_value(pTlv) pTlv->value

/* ogs_tlv_t pool related functions */
ogs_tlv_t *ogs_tlv_get(void);
void ogs_tlv_free(ogs_tlv_t *tlv);
void ogs_tlv_free_all(ogs_tlv_t *root);

void ogs_tlv_init(void);
void ogs_tlv_final(void);

uint32_t ogs_tlv_pool_avail(void);

/* ogs_tlv_t encoding functions */
ogs_tlv_t *ogs_tlv_add(ogs_tlv_t *head, uint8_t mode,
    uint32_t type, uint32_t length, uint8_t instance, void *value);
ogs_tlv_t *ogs_tlv_copy(void *buff, uint32_t buff_len, uint8_t mode,
    uint32_t type, uint32_t length, uint8_t instance, void *value);
ogs_tlv_t *ogs_tlv_embed(ogs_tlv_t *parent, uint8_t mode,
    uint32_t type, uint32_t length, uint8_t instance, void *value);

uint32_t ogs_tlv_render(ogs_tlv_t *root, void *data, uint32_t length);

/* ogs_tlv_t parsing functions */
uint8_t *tlv_get_element(ogs_tlv_t *tlv, uint8_t *blk, uint8_t mode);
uint8_t *tlv_get_element_fixed(ogs_tlv_t *tlv, uint8_t *blk, uint8_t mode, uint32_t fixed_length);
ogs_tlv_t *ogs_tlv_parse_block(uint32_t length, void *data, uint8_t mode);
ogs_tlv_t *ogs_tlv_parse_embedded_block(ogs_tlv_t *tlv, uint8_t mode);

/* tlv operation-related function */
ogs_tlv_t *ogs_tlv_find(ogs_tlv_t *root, uint32_t type);
ogs_tlv_t *ogs_tlv_find_root(ogs_tlv_t *tlv);
uint32_t ogs_tlv_calc_length(ogs_tlv_t *tlv);
uint32_t ogs_tlv_calc_count(ogs_tlv_t *tlv);
uint8_t ogs_tlv_value_8(ogs_tlv_t *tlv);
uint16_t ogs_tlv_value_16(ogs_tlv_t *tlv);
uint32_t ogs_tlv_value_32(ogs_tlv_t *tlv);

#ifdef __cplusplus
}
#endif

#endif /* OGS_OGS_TLV_H */
