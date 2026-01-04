#pragma once

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Returns 1 if `path` points to an executable regular file. */
int path_is_executable(const char *path);

/* Resolves an executable from argv0.
   - If argv0 contains '/', it is checked directly.
   - Otherwise PATH is searched.

   On success: writes resolved path to `out` and returns 1.
   On failure: returns 0.
*/
int path_resolve_executable(const char *argv0, char *out, size_t out_cap);

#ifdef __cplusplus
}
#endif
