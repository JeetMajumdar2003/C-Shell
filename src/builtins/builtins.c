#include "shell/builtins/builtins.h"
#include "shell/compat.h"
#include "shell/path/path.h"

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

static void write_str(const char *s) {
  if (!s)
    return;
  (void)write(STDOUT_FILENO, s, strlen(s));
}

BuiltinKind builtins_classify(const char *name) {
  if (!name)
    return BUILTIN_NONE;
  if (strcmp(name, "echo") == 0)
    return BUILTIN_ECHO;
  if (strcmp(name, "exit") == 0)
    return BUILTIN_EXIT;
  if (strcmp(name, "type") == 0)
    return BUILTIN_TYPE;
  if (strcmp(name, "pwd") == 0)
    return BUILTIN_PWD;
  if (strcmp(name, "cd") == 0)
    return BUILTIN_CD;
  if (strcmp(name, "history") == 0)
    return BUILTIN_HISTORY;
  return BUILTIN_NONE;
}

int builtin_requires_parent(BuiltinKind k) {
  /* cd/exit must run in parent; history mutators should run in parent to persist */
  return (k == BUILTIN_CD || k == BUILTIN_EXIT || k == BUILTIN_HISTORY);
}

static void builtin_echo(const ShellCommand *cmd) {
  int argc = cmd->argc;
  char **argv = cmd->argv;

  if (argc <= 1) {
    const char nl = '\n';
    write(STDOUT_FILENO, &nl, 1);
    return;
  }

  char outbuf[4096];
  size_t pos = 0;
  pos += (size_t)snprintf(outbuf + pos, sizeof(outbuf) - pos, "%s", argv[1]);
  for (int i = 2; i < argc && pos + 1 < sizeof(outbuf); ++i) {
    pos += (size_t)snprintf(outbuf + pos, sizeof(outbuf) - pos, " %s", argv[i]);
  }
  if (pos < sizeof(outbuf))
    outbuf[pos++] = '\n';
  write(STDOUT_FILENO, outbuf, pos);
}

static void builtin_pwd(void) {
  char cwd[PATH_MAX + 1];
  if (getcwd(cwd, sizeof(cwd)) != NULL) {
    write_str(cwd);
    write_str("\n");
  } else {
    perror("pwd");
  }
}

static void builtin_cd(const ShellCommand *cmd) {
  if (cmd->argc < 2)
    return;

  const char *arg = cmd->argv[1];

  if (arg[0] == '~') {
    char target[PATH_MAX + 1];
    const char *home = getenv("HOME");
    if (!home) {
      printf("cd: %s: No such file or directory\n", arg);
      return;
    }
    if (arg[1] == '\0') {
      strncpy(target, home, sizeof(target));
      target[sizeof(target) - 1] = '\0';
    } else if (arg[1] == '/') {
      snprintf(target, sizeof(target), "%s%s", home, arg + 1);
    } else {
      printf("cd: %s: No such file or directory\n", arg);
      return;
    }

    struct stat st;
    if (stat(target, &st) != 0 || !S_ISDIR(st.st_mode)) {
      printf("cd: %s: No such file or directory\n", arg);
      return;
    }
    if (chdir(target) != 0) {
      printf("cd: %s: No such file or directory\n", arg);
    }
    return;
  }

  /* Absolute or relative path */
  struct stat st;
  if (stat(arg, &st) != 0 || !S_ISDIR(st.st_mode)) {
    printf("cd: %s: No such file or directory\n", arg);
    return;
  }
  if (chdir(arg) != 0) {
    printf("cd: %s: No such file or directory\n", arg);
  }
}

static void builtin_type(const ShellCommand *cmd) {
  if (cmd->argc < 2)
    return;

  const char *name = cmd->argv[1];
  BuiltinKind k = builtins_classify(name);
  if (k != BUILTIN_NONE) {
    printf("%s is a shell builtin\n", name);
    return;
  }

  char resolved[PATH_MAX + 1];
  if (path_resolve_executable(name, resolved, sizeof(resolved))) {
    printf("%s is %s\n", name, resolved);
  } else {
    printf("%s: not found\n", name);
  }
}

static void builtin_history(const ShellCommand *cmd, ShellContext *ctx) {
  if (!ctx)
    return;

  int argc = cmd->argc;
  char **argv = cmd->argv;

  if (argc >= 2 && strcmp(argv[1], "-r") == 0 && argc >= 3) {
    history_load_file(&ctx->history, argv[2]);
    return;
  }
  if (argc >= 2 && strcmp(argv[1], "-w") == 0 && argc >= 3) {
    history_save_file(&ctx->history, argv[2]);
    return;
  }
  if (argc >= 2 && strcmp(argv[1], "-a") == 0 && argc >= 3) {
    history_append_file(&ctx->history, argv[2]);
    return;
  }

  int n = -1;
  if (argc >= 2) {
    char *endp = NULL;
    long val = strtol(argv[1], &endp, 10);
    if (endp != argv[1] && val > 0)
      n = (int)val;
  }
  history_print(&ctx->history, n, stdout);
}

int builtin_run(BuiltinKind k, const ShellCommand *cmd, ShellContext *ctx, int in_child,
                int *should_exit) {
  if (should_exit)
    *should_exit = 0;
  if (!cmd || cmd->argc <= 0 || !cmd->argv || !cmd->argv[0])
    return 0;

  switch (k) {
  case BUILTIN_ECHO:
    builtin_echo(cmd);
    if (in_child)
      _exit(0);
    return 0;

  case BUILTIN_PWD:
    builtin_pwd();
    if (in_child)
      _exit(0);
    return 0;

  case BUILTIN_CD:
    builtin_cd(cmd);
    if (in_child)
      _exit(0);
    return 0;

  case BUILTIN_TYPE:
    builtin_type(cmd);
    if (in_child)
      _exit(0);
    return 0;

  case BUILTIN_HISTORY:
    builtin_history(cmd, ctx);
    if (in_child)
      _exit(0);
    return 0;

  case BUILTIN_EXIT:
    /* Preserve existing behavior: exit only when invoked without extra args */
    if (cmd->argc == 1) {
      if (should_exit)
        *should_exit = 1;
    }
    if (in_child)
      _exit(0);
    return 0;

  case BUILTIN_NONE:
  default:
    printf("%s: command not found\n", cmd->argv[0]);
    if (in_child)
      _exit(127);
    return 127;
  }
}
