

#ifndef OGS_METRICS_H
#define OGS_METRICS_H

#include "app/ogs-app.h"

#define OGS_METRICS_INSIDE

#include "metrics/context.h"

#ifdef __cplusplus
extern "C" {
#endif

#undef OGS_METRICS_INSIDE

extern int __ogs_metrics_domain;

#undef OGS_LOG_DOMAIN
#define OGS_LOG_DOMAIN __ogs_metrics_domain

#ifdef __cplusplus
}
#endif

#endif /* OGS_METRICS_H */
