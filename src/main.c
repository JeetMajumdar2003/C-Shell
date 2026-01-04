#include <stdio.h>
#include <stdlib.h>

#include "shell/context.h"
#include "shell/repl/repl.h"

int main(void) {
  /* Flush after every printf */
  setbuf(stdout, NULL);

  ShellContext ctx;
  ctx.histfile_path = getenv("HISTFILE");
  history_init(&ctx.history, 1024);
  completion_state_init(&ctx.completion);

  if (ctx.histfile_path) {
    history_load_file(&ctx.history, ctx.histfile_path);
  }

  int rc = shell_repl_run(&ctx);
  history_free(&ctx.history);
  return rc;
}
