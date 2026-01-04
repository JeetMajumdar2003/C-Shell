#pragma once

#include "shell/context.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Runs the interactive loop. Returns 0 on normal exit. */
int shell_repl_run(ShellContext *ctx);

#ifdef __cplusplus
}
#endif
