#pragma once

#include "shell/redir/redir.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct ShellCommand {
  char **argv;
  int argc;
  ShellRedir redir;
} ShellCommand;

typedef struct ShellPipeline {
  ShellCommand *cmds;
  int count;

  /* backing allocations owned by this pipeline */
  void *storage;
} ShellPipeline;

/* Parses a command line (already tokenized in-place).

   The caller provides the argv array and argc from shell_parse_args_inplace().
   This function splits commands by '|' tokens and extracts redirections
   per-stage.

   The returned ShellPipeline must be freed with shell_pipeline_free().
*/
int shell_pipeline_from_argv(char *argv[], int argc, ShellPipeline *out);

void shell_pipeline_free(ShellPipeline *p);

#ifdef __cplusplus
}
#endif
