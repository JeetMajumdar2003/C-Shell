#pragma once

#include "shell/context.h"
#include "shell/parser/parser.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum BuiltinKind {
  BUILTIN_NONE = 0,
  BUILTIN_ECHO,
  BUILTIN_EXIT,
  BUILTIN_TYPE,
  BUILTIN_PWD,
  BUILTIN_CD,
  BUILTIN_HISTORY
} BuiltinKind;

BuiltinKind builtins_classify(const char *name);

/* Returns 1 if this builtin must run in the parent process to have an effect
   on the shell process (e.g., cd, exit, history file ops). */
int builtin_requires_parent(BuiltinKind k);

/* Runs builtin.

   - If `in_child` is nonzero, this function may call _exit().
   - If `should_exit` is set to 1, the caller should exit the REPL loop.

   Returns a shell-like exit status (0 on success, 127 for command-not-found).
*/
int builtin_run(BuiltinKind k, const ShellCommand *cmd, ShellContext *ctx, int in_child,
                int *should_exit);

#ifdef __cplusplus
}
#endif
