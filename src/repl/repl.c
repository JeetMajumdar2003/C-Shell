#include "shell/repl/repl.h"
#include "shell/builtins/builtins.h"
#include "shell/exec/exec.h"
#include "shell/line_edit/line_edit.h"
#include "shell/parser/parser.h"
#include "shell/redir/redir.h"
#include "shell/tokenizer/tokenizer.h"

#include <stdio.h>
#include <string.h>

int shell_repl_run(ShellContext *ctx) {
  if (!ctx)
    return 1;

  line_edit_enable_raw_mode();

  char command[1024];

  while (1) {
    printf("$ ");

    if (!line_edit_read_command(command, sizeof(command), &ctx->history, &ctx->completion)) {
      break;
    }

    if (command[0] == '\0')
      continue;

    /* include the command itself per requirements */
    history_add(&ctx->history, command);

    char temp[1024];
    strncpy(temp, command, sizeof(temp));
    temp[sizeof(temp) - 1] = '\0';

    char *argv[128];
    int argc = shell_parse_args_inplace(temp, argv, 128);
    if (argc <= 0)
      continue;

    ShellPipeline p;
    if (shell_pipeline_from_argv(argv, argc, &p) != 0) {
      continue;
    }

    if (p.count == 1) {
      const ShellCommand *c = &p.cmds[0];
      if (!c->argv || !c->argv[0]) {
        shell_pipeline_free(&p);
        continue;
      }

      BuiltinKind bk = builtins_classify(c->argv[0]);
      if (bk != BUILTIN_NONE) {
        int saved_out = -1;
        int saved_err = -1;
        (void)shell_redir_apply(&c->redir, &saved_out, &saved_err);

        int should_exit = 0;
        builtin_run(bk, c, ctx, 0, &should_exit);

        shell_redir_restore(saved_out, saved_err);
        shell_pipeline_free(&p);

        if (should_exit)
          break;
        continue;
      }

      (void)shell_execute_pipeline(&p, ctx);
      shell_pipeline_free(&p);
      continue;
    }

    (void)shell_execute_pipeline(&p, ctx);
    shell_pipeline_free(&p);
  }

  /* Save history to HISTFILE on exit if set */
  if (ctx->histfile_path) {
    history_save_file(&ctx->history, ctx->histfile_path);
  }

  line_edit_disable_raw_mode();
  return 0;
}
