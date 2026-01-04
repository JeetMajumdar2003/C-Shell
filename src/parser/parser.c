#include "shell/parser/parser.h"
#include "shell/redir/redir.h"

#include <stdlib.h>
#include <string.h>

int shell_pipeline_from_argv(char *argv[], int argc, ShellPipeline *out) {
  if (!out)
    return -1;
  memset(out, 0, sizeof(*out));
  if (!argv || argc <= 0)
    return -1;

  int stages = 1;
  for (int i = 0; i < argc; ++i) {
    if (strcmp(argv[i], "|") == 0)
      stages++;
  }
  if (stages <= 0)
    return -1;

  ShellCommand *cmds = calloc((size_t)stages, sizeof(ShellCommand));
  if (!cmds)
    return -1;

  int cur_stage = 0;
  int start = 0;
  for (int i = 0; i <= argc; ++i) {
    int at_end = (i == argc);
    int at_pipe = (!at_end && strcmp(argv[i], "|") == 0);
    if (!at_end && !at_pipe)
      continue;

    int seg_len = i - start;
    if (seg_len < 0)
      seg_len = 0;

    char **segv = malloc(((size_t)seg_len + 1U) * sizeof(char *));
    if (!segv) {
      /* free partially built */
      for (int k = 0; k < cur_stage; ++k)
        free(cmds[k].argv);
      free(cmds);
      return -1;
    }

    for (int j = 0; j < seg_len; ++j)
      segv[j] = argv[start + j];
    segv[seg_len] = NULL;

    cmds[cur_stage].argv = segv;
    cmds[cur_stage].argc = seg_len;

    /* Extract redirections from this stage */
    cmds[cur_stage].redir = shell_redir_extract(cmds[cur_stage].argv, &cmds[cur_stage].argc);

    cur_stage++;
    start = i + 1;
  }

  out->cmds = cmds;
  out->count = stages;
  out->storage = NULL;
  return 0;
}

void shell_pipeline_free(ShellPipeline *p) {
  if (!p)
    return;
  if (p->cmds) {
    for (int i = 0; i < p->count; ++i) {
      free(p->cmds[i].argv);
    }
    free(p->cmds);
  }
  p->cmds = NULL;
  p->count = 0;
  p->storage = NULL;
}
