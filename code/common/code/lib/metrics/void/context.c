

#include "ogs-metrics.h"

typedef struct ogs_metrics_server_s {
    int unused;
} ogs_metrics_server_t;
typedef struct ogs_metrics_spec_s {
    int unused;
} ogs_metrics_spec_t;
typedef struct ogs_metrics_inst_s {
    int unused;
} ogs_metrics_inst_t;

void ogs_metrics_server_init(ogs_metrics_context_t *ctx)
{
}

void ogs_metrics_server_open(ogs_metrics_context_t *ctx)
{
}

void ogs_metrics_server_close(ogs_metrics_context_t *ctx)
{
}

void ogs_metrics_server_final(ogs_metrics_context_t *ctx)
{
}

ogs_metrics_server_t *ogs_metrics_server_add(
        ogs_sockaddr_t *addr, ogs_sockopt_t *option)
{
    return (ogs_metrics_server_t *)1;
}

void ogs_metrics_server_remove(ogs_metrics_server_t *server)
{
}

void ogs_metrics_server_remove_all(void)
{
}

void ogs_metrics_spec_init(ogs_metrics_context_t *ctx)
{
}

void ogs_metrics_spec_final(ogs_metrics_context_t *ctx)
{
}

ogs_metrics_spec_t *ogs_metrics_spec_new(
        ogs_metrics_context_t *ctx, ogs_metrics_metric_type_t type,
        const char *name, const char *description,
        int initial_val, unsigned int num_labels, const char ** labels,
        ogs_metrics_histogram_params_t *histogram_params)
{
    return (ogs_metrics_spec_t *)1;
}

void ogs_metrics_spec_free(ogs_metrics_spec_t *spec)
{
}

ogs_metrics_inst_t *ogs_metrics_inst_new(
        ogs_metrics_spec_t *spec,
        unsigned int num_labels, const char **label_values)
{
    return (ogs_metrics_inst_t *)1;
}

void ogs_metrics_inst_free(ogs_metrics_inst_t *inst)
{
}

void ogs_metrics_inst_set(ogs_metrics_inst_t *inst, int val)
{
}

void ogs_metrics_inst_reset(ogs_metrics_inst_t *inst)
{
}

void ogs_metrics_inst_add(ogs_metrics_inst_t *inst, int val)
{
}
