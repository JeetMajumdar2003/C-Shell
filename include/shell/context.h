#pragma once

#include <stddef.h>

#include "shell/completion/completion.h"
#include "shell/history/history.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct ShellContext {
  History history;
  CompletionState completion;
  const char *histfile_path; /* points into environ; do not free */
} ShellContext;

#ifdef __cplusplus
}
#endif
