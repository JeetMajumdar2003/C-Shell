#pragma once

#include "shell/context.h"
#include "shell/parser/parser.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Executes the pipeline and waits for completion.
   Returns 0 on success, non-zero on execution error.
*/
int shell_execute_pipeline(const ShellPipeline *p, ShellContext *ctx);

#ifdef __cplusplus
}
#endif
