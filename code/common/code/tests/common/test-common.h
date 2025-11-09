

#ifndef TEST_COMMON_H
#define TEST_COMMON_H

#ifdef __cplusplus
extern "C" {
#endif

#include "ogs-app.h"
#include "ogs-dbi.h"
#include "ogs-sctp.h"
#include "ogs-gtp.h"
#include "ogs-diameter-common.h"
#include "ogs-nas-eps.h"
#include "ogs-nas-5gs.h"

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wredundant-decls"
#include "ogs-ngap.h"
#include "ogs-s1ap.h"
#pragma GCC diagnostic pop

#include "ogs-sbi.h"

#include "core/abts.h"

#define OGS_TEST_INSIDE

#include "common/context.h"
#include "common/sctp.h"
#include "common/gtpu.h"
#include "common/application.h"
#include "common/gmm-build.h"
#include "common/gmm-handler.h"
#include "common/gsm-build.h"
#include "common/gsm-handler.h"
#include "common/nas-path.h"
#include "common/nas-encoder.h"
#include "common/nas-security.h"

#include "common/ngap-build.h"
#include "common/ngap-handler.h"
#include "common/ngap-path.h"

#include "common/s1ap-build.h"
#include "common/s1ap-handler.h"
#include "common/s1ap-path.h"

#include "common/emm-build.h"
#include "common/emm-handler.h"
#include "common/esm-build.h"
#include "common/esm-handler.h"

#include "common/sgsap-build.h"

#undef OGS_LOG_DOMAIN
#define OGS_LOG_DOMAIN 1

#define SEND_UE_CONTEXT_RELEASE_COMMAND_IN_INTEGRITY_UNPROTECTED 0
#define SEND_UE_CONTEXT_RELEASE_COMMAND_IN_INTEGRITY_PROTECTED 1

#undef OGS_TEST_INSIDE

#ifdef __cplusplus
}
#endif

#endif /* TEST_COMMON_H */
