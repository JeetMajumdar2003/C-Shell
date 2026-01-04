#include "shell/path/path.h"
#include "shell/compat.h"

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

int path_is_executable(const char *path) {
  struct stat st;
  if (!path)
    return 0;
  if (stat(path, &st) != 0)
    return 0;
  if (!S_ISREG(st.st_mode))
    return 0;
  return (st.st_mode & (S_IXUSR | S_IXGRP | S_IXOTH)) != 0;
}

int path_resolve_executable(const char *argv0, char *out, size_t out_cap) {
  if (!argv0 || !out || out_cap == 0)
    return 0;

  if (strchr(argv0, '/') != NULL) {
    if (path_is_executable(argv0)) {
      strncpy(out, argv0, out_cap);
      out[out_cap - 1] = '\0';
      return 1;
    }
    return 0;
  }

  const char *path_env = getenv("PATH");
  if (!path_env)
    return 0;

  char *paths = strdup(path_env);
  if (!paths)
    return 0;

  int found = 0;
  char *saveptr = NULL;
  char *dir = strtok_r(paths, ":", &saveptr);
  while (dir) {
    const char *d = dir[0] == '\0' ? "." : dir;
    char cand[PATH_MAX + 1];
    snprintf(cand, sizeof(cand), "%s/%s", d, argv0);
    if (path_is_executable(cand)) {
      strncpy(out, cand, out_cap);
      out[out_cap - 1] = '\0';
      found = 1;
      break;
    }
    dir = strtok_r(NULL, ":", &saveptr);
  }

  free(paths);
  return found;
}
