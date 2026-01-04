#pragma once

/* Provide a portable fallback for PATH_MAX when it isn't defined by the
   platform headers. This keeps code that assumes PATH_MAX robust across
   environments (e.g., strict C standards, different libc setups). */

#include <limits.h>
#include <unistd.h>

/* If PATH_MAX isn't already defined, prefer POSIX constant, then fallback
   to a reasonable default. */
#ifndef PATH_MAX
#ifdef _POSIX_PATH_MAX
#define PATH_MAX _POSIX_PATH_MAX
#elif defined(PATH_MAX)
/* already defined above */
#else
#define PATH_MAX 4096
#endif
#endif
