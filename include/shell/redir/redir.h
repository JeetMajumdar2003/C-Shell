#pragma once

#ifdef __cplusplus
extern "C" {
#endif

typedef struct ShellRedir {
  const char *stdout_path;
  const char *stderr_path;
  int stdout_append;
  int stderr_append;
} ShellRedir;

/* Extracts at most one stdout and one stderr redirection from argv.
   Recognized tokens:
     - stdout: >, 1>, >>, 1>>
     - stderr: 2>, 2>>

   Mutates argv by removing the redirection token + filename and compacting.
*/
ShellRedir shell_redir_extract(char *argv[], int *pargc);

/* Apply/restore redirections in the current process.

   On success, saved fds are set to valid descriptors (>=0) that must be passed
   to shell_redir_restore(). If a redirection path fails to open, this returns -1.
*/
int shell_redir_apply(const ShellRedir *r, int *saved_stdout, int *saved_stderr);

void shell_redir_restore(int saved_stdout, int saved_stderr);

#ifdef __cplusplus
}
#endif
