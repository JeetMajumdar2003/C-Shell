#include "shell/completion/completion.h"
#include "shell/compat.h"

#include <dirent.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

static int cmp_strptr(const void *a, const void *b) {
  const char *const *pa = a;
  const char *const *pb = b;
  return strcmp(*pa, *pb);
}

void completion_state_init(CompletionState *s) {
  if (!s)
    return;
  s->last_tab_buf[0] = '\0';
  s->last_tab_len = 0;
  s->tab_was_pressed_once = 0;
}

static int is_executable_regular(const char *path) {
  struct stat st;
  if (stat(path, &st) != 0)
    return 0;
  if (!S_ISREG(st.st_mode))
    return 0;
  return (st.st_mode & (S_IXUSR | S_IXGRP | S_IXOTH)) != 0;
}

void completion_on_tab(char *buf, size_t *len, size_t cap, CompletionState *state) {
  if (!buf || !len || cap == 0 || !state)
    return;

  /* Only complete the first token (no whitespace typed yet) */
  for (size_t i = 0; i < *len; ++i) {
    if (buf[i] == ' ' || buf[i] == '\t' || buf[i] == '\n' || buf[i] == '\r')
      return;
  }
  if (*len == 0)
    return;

  const char *a = "echo";
  const char *b = "exit";
  const char *c = "history";
  int match_a = (strncmp(a, buf, *len) == 0);
  int match_b = (strncmp(b, buf, *len) == 0);
  int match_c = (strncmp(c, buf, *len) == 0);

  int builtin_matches = match_a + match_b + match_c;
  if (builtin_matches == 1) {
    const char *full = match_a ? a : (match_b ? b : c);
    size_t full_len = strlen(full);

    if (*len >= full_len) {
      /* Already complete; just add a space if not present */
      if (*len + 1 < cap && (*len == 0 || buf[*len - 1] != ' ')) {
        buf[(*len)++] = ' ';
        buf[*len] = '\0';
        fputc(' ', stdout);
      }
      state->tab_was_pressed_once = 0;
      return;
    }

    for (size_t i = *len; i < full_len && *len + 1 < cap; ++i) {
      buf[(*len)++] = full[i];
      fputc(full[i], stdout);
    }
    if (*len + 1 < cap) {
      buf[(*len)++] = ' ';
      fputc(' ', stdout);
    }
    buf[*len] = '\0';
    state->tab_was_pressed_once = 0;
    return;
  }

  if (builtin_matches > 1)
    return;

  /* Gather all matching executables from PATH (unique by name) */
  char *matches[256];
  int matches_count = 0;

  const char *path_env = getenv("PATH");
  if (path_env) {
    char *paths = strdup(path_env);
    if (paths) {
      char *saveptr = NULL;
      char *dir = strtok_r(paths, ":", &saveptr);
      while (dir) {
        const char *d = dir[0] == '\0' ? "." : dir;
        DIR *dp = opendir(d);
        if (dp) {
          struct dirent *ent;
          while ((ent = readdir(dp)) != NULL) {
            if (strncmp(ent->d_name, buf, *len) != 0)
              continue;
            if (strcmp(ent->d_name, ".") == 0 || strcmp(ent->d_name, "..") == 0)
              continue;

            char cand[PATH_MAX + 1];
            snprintf(cand, sizeof(cand), "%s/%s", d, ent->d_name);
            if (!is_executable_regular(cand))
              continue;

            int dup = 0;
            for (int k = 0; k < matches_count; ++k) {
              if (strcmp(matches[k], ent->d_name) == 0) {
                dup = 1;
                break;
              }
            }
            if (!dup && matches_count < 256) {
              matches[matches_count++] = strdup(ent->d_name);
            }
          }
          closedir(dp);
        }
        dir = strtok_r(NULL, ":", &saveptr);
      }
      free(paths);
    }
  }

  if (matches_count == 0) {
    fputc('\x07', stdout);
    state->tab_was_pressed_once = 0;
    return;
  }

  if (matches_count == 1) {
    const char *full = matches[0];
    size_t full_len = strlen(full);

    if (*len < full_len) {
      for (size_t i = *len; i < full_len && *len + 1 < cap; ++i) {
        buf[(*len)++] = full[i];
        fputc(full[i], stdout);
      }
    }

    if (*len + 1 < cap) {
      buf[(*len)++] = ' ';
      fputc(' ', stdout);
    }
    buf[*len] = '\0';

    free(matches[0]);
    state->tab_was_pressed_once = 0;
    return;
  }

  /* Multiple matches: compute LCP */
  size_t lcp_len = strlen(matches[0]);
  for (int i = 1; i < matches_count; ++i) {
    size_t j = 0;
    while (j < lcp_len && matches[i][j] && matches[0][j] && matches[i][j] == matches[0][j])
      j++;
    lcp_len = j;
  }

  if (lcp_len > *len) {
    for (size_t i = *len; i < lcp_len && *len + 1 < cap; ++i) {
      buf[(*len)++] = matches[0][i];
      fputc(matches[0][i], stdout);
    }
    buf[*len] = '\0';
    state->tab_was_pressed_once = 0;
    for (int i = 0; i < matches_count; ++i)
      free(matches[i]);
    return;
  }

  /* No further expansion. Second-tab prints list. */
  if (state->tab_was_pressed_once && state->last_tab_len == *len &&
      strncmp(state->last_tab_buf, buf, *len) == 0) {
    qsort(matches, matches_count, sizeof(char *), cmp_strptr);

    fputc('\n', stdout);
    for (int i = 0; i < matches_count; ++i) {
      fputs(matches[i], stdout);
      if (i + 1 < matches_count)
        fputs("  ", stdout);
    }
    fputc('\n', stdout);

    fputs("$ ", stdout);
    fwrite(buf, 1, *len, stdout);
    fflush(stdout);

    state->tab_was_pressed_once = 0;
    for (int i = 0; i < matches_count; ++i)
      free(matches[i]);
    return;
  }

  fputc('\x07', stdout);
  if (*len < sizeof(state->last_tab_buf)) {
    memcpy(state->last_tab_buf, buf, *len);
    state->last_tab_buf[*len] = '\0';
    state->last_tab_len = *len;
    state->tab_was_pressed_once = 1;
  } else {
    state->last_tab_len = 0;
    state->tab_was_pressed_once = 0;
  }

  for (int i = 0; i < matches_count; ++i)
    free(matches[i]);
}
