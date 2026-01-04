#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "shell/parser/parser.h"
#include "shell/path/path.h"
#include "shell/redir/redir.h"
#include "shell/tokenizer/tokenizer.h"

#define ASSERT_TRUE(expr)                                                                          \
  do {                                                                                             \
    if (!(expr)) {                                                                                 \
      fprintf(stderr, "ASSERT_TRUE failed: %s (%s:%d)\n", #expr, __FILE__, __LINE__);              \
      return 1;                                                                                    \
    }                                                                                              \
  } while (0)

#define ASSERT_EQ_INT(a, b)                                                                        \
  do {                                                                                             \
    int _a = (a);                                                                                  \
    int _b = (b);                                                                                  \
    if (_a != _b) {                                                                                \
      fprintf(stderr, "ASSERT_EQ_INT failed: %s=%d %s=%d (%s:%d)\n", #a, _a, #b, _b, __FILE__,     \
              __LINE__);                                                                           \
      return 1;                                                                                    \
    }                                                                                              \
  } while (0)

static int streq(const char *a, const char *b) {
  if (!a || !b)
    return 0;
  return strcmp(a, b) == 0;
}

#define ASSERT_STREQ(a, b)                                                                         \
  do {                                                                                             \
    const char *_a = (a);                                                                          \
    const char *_b = (b);                                                                          \
    if (!streq(_a, _b)) {                                                                          \
      fprintf(stderr, "ASSERT_STREQ failed: '%s' != '%s' (%s:%d)\n", _a ? _a : "(null)",           \
              _b ? _b : "(null)", __FILE__, __LINE__);                                             \
      return 1;                                                                                    \
    }                                                                                              \
  } while (0)

static int test_tokenizer_concat_and_escapes(void) {
  char buf[128];
  strcpy(buf, "echo \"a\"b'c' foo\\ bar");

  char *argv[16];
  int argc = shell_parse_args_inplace(buf, argv, 16);

  ASSERT_EQ_INT(argc, 3);
  ASSERT_STREQ(argv[0], "echo");
  ASSERT_STREQ(argv[1], "abc");
  ASSERT_STREQ(argv[2], "foo bar");
  return 0;
}

static int test_tokenizer_double_quote_backslash_rules(void) {
  char buf[128];
  strcpy(buf, "echo \"a\\\"b\\\\c\\q\"");

  char *argv[16];
  int argc = shell_parse_args_inplace(buf, argv, 16);

  ASSERT_EQ_INT(argc, 2);
  ASSERT_STREQ(argv[0], "echo");
  /* Inside double-quotes: \\" -> \" ; \\\\ -> \\ ; other backslashes are literal */
  ASSERT_STREQ(argv[1], "a\"b\\c\\q");
  return 0;
}

static int test_parser_pipeline_split(void) {
  char *argv[] = {"echo", "hi", "|", "wc", "-c", NULL};
  int argc = 5;

  ShellPipeline p;
  ASSERT_EQ_INT(shell_pipeline_from_argv(argv, argc, &p), 0);

  ASSERT_EQ_INT(p.count, 2);
  ASSERT_EQ_INT(p.cmds[0].argc, 2);
  ASSERT_STREQ(p.cmds[0].argv[0], "echo");
  ASSERT_STREQ(p.cmds[0].argv[1], "hi");

  ASSERT_EQ_INT(p.cmds[1].argc, 2);
  ASSERT_STREQ(p.cmds[1].argv[0], "wc");
  ASSERT_STREQ(p.cmds[1].argv[1], "-c");

  shell_pipeline_free(&p);
  return 0;
}

static int test_redir_extract_and_apply(void) {
  char out_template[] = "/tmp/shell_test_outXXXXXX";
  int out_fd = mkstemp(out_template);
  ASSERT_TRUE(out_fd >= 0);
  close(out_fd);

  char err_template[] = "/tmp/shell_test_errXXXXXX";
  int err_fd = mkstemp(err_template);
  ASSERT_TRUE(err_fd >= 0);
  close(err_fd);

  char *argv[] = {"echo", "hi", ">", out_template, "2>", err_template, NULL};
  int argc = 6;

  ShellRedir r = shell_redir_extract(argv, &argc);
  ASSERT_STREQ(r.stdout_path, out_template);
  ASSERT_STREQ(r.stderr_path, err_template);
  ASSERT_EQ_INT(r.stdout_append, 0);
  ASSERT_EQ_INT(r.stderr_append, 0);

  ASSERT_EQ_INT(argc, 2);
  ASSERT_STREQ(argv[0], "echo");
  ASSERT_STREQ(argv[1], "hi");

  int saved_out = -1;
  int saved_err = -1;
  ASSERT_EQ_INT(shell_redir_apply(&r, &saved_out, &saved_err), 0);

  const char *msg_out = "OUT";
  const char *msg_err = "ERR";
  ASSERT_EQ_INT((int)write(STDOUT_FILENO, msg_out, strlen(msg_out)), (int)strlen(msg_out));
  ASSERT_EQ_INT((int)write(STDERR_FILENO, msg_err, strlen(msg_err)), (int)strlen(msg_err));

  shell_redir_restore(saved_out, saved_err);

  /* verify contents */
  int fd = open(out_template, O_RDONLY);
  ASSERT_TRUE(fd >= 0);
  char buf[16] = {0};
  ssize_t n = read(fd, buf, sizeof(buf) - 1);
  close(fd);
  ASSERT_TRUE(n == (ssize_t)strlen(msg_out));
  ASSERT_STREQ(buf, msg_out);

  fd = open(err_template, O_RDONLY);
  ASSERT_TRUE(fd >= 0);
  memset(buf, 0, sizeof(buf));
  n = read(fd, buf, sizeof(buf) - 1);
  close(fd);
  ASSERT_TRUE(n == (ssize_t)strlen(msg_err));
  ASSERT_STREQ(buf, msg_err);

  unlink(out_template);
  unlink(err_template);
  return 0;
}

static int test_path_resolve(void) {
  /* These should exist on typical Linux images used by CI/Codespaces. */
  ASSERT_TRUE(path_is_executable("/bin/sh"));

  char out[512];
  ASSERT_TRUE(path_resolve_executable("sh", out, sizeof(out)));
  ASSERT_TRUE(out[0] == '/');
  ASSERT_TRUE(path_is_executable(out));
  return 0;
}

int main(void) {
  struct {
    const char *name;
    int (*fn)(void);
  } tests[] = {
      {"tokenizer_concat_and_escapes", test_tokenizer_concat_and_escapes},
      {"tokenizer_double_quote_backslash_rules", test_tokenizer_double_quote_backslash_rules},
      {"parser_pipeline_split", test_parser_pipeline_split},
      {"redir_extract_and_apply", test_redir_extract_and_apply},
      {"path_resolve", test_path_resolve},
  };

  int failures = 0;
  for (size_t i = 0; i < sizeof(tests) / sizeof(tests[0]); ++i) {
    int rc = tests[i].fn();
    if (rc != 0) {
      fprintf(stderr, "[FAIL] %s\n", tests[i].name);
      failures++;
    }
  }

  if (failures == 0) {
    fprintf(stderr, "[OK] %zu tests\n", sizeof(tests) / sizeof(tests[0]));
    return 0;
  }

  fprintf(stderr, "[FAIL] %d test(s) failed\n", failures);
  return 1;
}
