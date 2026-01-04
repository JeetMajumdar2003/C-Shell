#include "shell/redir/redir.h"

#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

static const char *extract_one(char *argv[], int *pargc, const char *tok1, const char *tok2,
                               int *append_flag) {
  int argc = *pargc;
  for (int i = 0; i < argc; ++i) {
    if (strcmp(argv[i], tok1) == 0 || (tok2 && strcmp(argv[i], tok2) == 0)) {
      if (i + 1 >= argc)
        return NULL; /* no filename */
      const char *fname = argv[i + 1];
      /* shift left to remove token and filename */
      for (int j = i + 2; j < argc; ++j)
        argv[j - 2] = argv[j];
      argc -= 2;
      argv[argc] = NULL;
      *pargc = argc;
      if (append_flag)
        *append_flag = 1;
      return fname;
    }
  }
  return NULL;
}

ShellRedir shell_redir_extract(char *argv[], int *pargc) {
  ShellRedir r = {0};

  /* stdout */
  r.stdout_path = extract_one(argv, pargc, ">>", "1>>", &r.stdout_append);
  if (!r.stdout_path) {
    r.stdout_path = extract_one(argv, pargc, ">", "1>", NULL);
    r.stdout_append = 0;
  }

  /* stderr */
  r.stderr_path = extract_one(argv, pargc, "2>>", NULL, &r.stderr_append);
  if (!r.stderr_path) {
    r.stderr_path = extract_one(argv, pargc, "2>", NULL, NULL);
    r.stderr_append = 0;
  }

  return r;
}

int shell_redir_apply(const ShellRedir *r, int *saved_stdout, int *saved_stderr) {
  if (saved_stdout)
    *saved_stdout = -1;
  if (saved_stderr)
    *saved_stderr = -1;

  if (r && r->stdout_path) {
    int s = dup(STDOUT_FILENO);
    if (s < 0) {
      perror("dup");
      return -1;
    }

    int flags = O_WRONLY | O_CREAT | (r->stdout_append ? O_APPEND : O_TRUNC);
    int fd = open(r->stdout_path, flags, 0644);
    if (fd < 0) {
      perror(r->stdout_path);
      close(s);
      return -1;
    }
    if (dup2(fd, STDOUT_FILENO) < 0) {
      perror("dup2");
      close(fd);
      close(s);
      return -1;
    }
    close(fd);
    if (saved_stdout)
      *saved_stdout = s;
    else
      close(s);
  }

  if (r && r->stderr_path) {
    int s = dup(STDERR_FILENO);
    if (s < 0) {
      perror("dup");
      return -1;
    }

    int flags = O_WRONLY | O_CREAT | (r->stderr_append ? O_APPEND : O_TRUNC);
    int fd = open(r->stderr_path, flags, 0644);
    if (fd < 0) {
      perror(r->stderr_path);
      close(s);
      return -1;
    }
    if (dup2(fd, STDERR_FILENO) < 0) {
      perror("dup2");
      close(fd);
      close(s);
      return -1;
    }
    close(fd);
    if (saved_stderr)
      *saved_stderr = s;
    else
      close(s);
  }

  return 0;
}

void shell_redir_restore(int saved_stdout, int saved_stderr) {
  if (saved_stdout >= 0) {
    dup2(saved_stdout, STDOUT_FILENO);
    close(saved_stdout);
  }
  if (saved_stderr >= 0) {
    dup2(saved_stderr, STDERR_FILENO);
    close(saved_stderr);
  }
}
