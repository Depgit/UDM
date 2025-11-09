

#if !defined(OGS_CORE_INSIDE) && !defined(OGS_CORE_COMPILATION)
#error "This header cannot be included directly."
#endif

#ifndef OGS_QUEUE_H
#define OGS_QUEUE_H

#ifdef __cplusplus
extern "C" {
#endif

typedef struct ogs_queue_s ogs_queue_t;

ogs_queue_t *ogs_queue_create(unsigned int capacity);
void ogs_queue_destroy(ogs_queue_t *queue);

int ogs_queue_push(ogs_queue_t *queue, void *data);
int ogs_queue_pop(ogs_queue_t *queue, void **data);

int ogs_queue_trypush(ogs_queue_t *queue, void *data);
int ogs_queue_trypop(ogs_queue_t *queue, void **data);

int ogs_queue_timedpush(ogs_queue_t *queue, void *data, ogs_time_t timeout);
int ogs_queue_timedpop(ogs_queue_t *queue, void **data, ogs_time_t timeout);

unsigned int ogs_queue_size(ogs_queue_t *queue);

int ogs_queue_interrupt_all(ogs_queue_t *queue);
int ogs_queue_term(ogs_queue_t *queue);


#ifdef __cplusplus
}
#endif

#endif /* OGS_QUEUE_H */
