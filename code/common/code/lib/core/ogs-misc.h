

#if !defined(OGS_CORE_INSIDE) && !defined(OGS_CORE_COMPILATION)
#error "This header cannot be included directly."
#endif

#ifndef OGS_MISC_H
#define OGS_MISC_H

#ifdef __cplusplus
extern "C" {
#endif

void ogs_path_remove_last_component(char *dir, const char *path);
bool ogs_path_is_absolute(const char *filename);

#ifdef __cplusplus
}
#endif

#endif /* OGS_MISC_H */
