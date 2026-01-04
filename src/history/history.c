#include "shell/history/history.h"

#include <stdlib.h>
#include <string.h>

static char *xstrdup(const char *s) {
  if (!s)
    return NULL;
  size_t n = strlen(s);
  char *p = malloc(n + 1);
  if (!p)
    return NULL;
  memcpy(p, s, n + 1);
  return p;
}

static void ensure_items_cap(History *h, size_t need) {
  if (h->cap >= need)
    return;
  size_t new_cap = h->cap ? h->cap : 16;
  while (new_cap < need)
    new_cap *= 2;
  char **nitems = realloc(h->items, new_cap * sizeof(char *));
  if (!nitems)
    return; /* best-effort */
  h->items = nitems;
  h->cap = new_cap;
}

static void ensure_files_cap(History *h, size_t need) {
  if (h->files_cap >= need)
    return;
  size_t new_cap = h->files_cap ? h->files_cap : 8;
  while (new_cap < need)
    new_cap *= 2;
  HistoryFilePos *nf = realloc(h->files, new_cap * sizeof(HistoryFilePos));
  if (!nf)
    return;
  h->files = nf;
  h->files_cap = new_cap;
}

void history_init(History *h, size_t max_entries) {
  memset(h, 0, sizeof(*h));
  h->max = max_entries ? max_entries : 1024;
}

void history_free(History *h) {
  if (!h)
    return;
  for (size_t i = 0; i < h->len; ++i)
    free(h->items[i]);
  free(h->items);

  for (size_t i = 0; i < h->files_len; ++i)
    free(h->files[i].path);
  free(h->files);

  memset(h, 0, sizeof(*h));
}

void history_add(History *h, const char *line) {
  if (!h || !line)
    return;

  if (h->len >= h->max) {
    /* drop oldest */
    free(h->items[0]);
    memmove(&h->items[0], &h->items[1], (h->len - 1) * sizeof(char *));
    h->len--;

    /* Adjust per-file indices (they refer to history indices) */
    for (size_t i = 0; i < h->files_len; ++i) {
      if (h->files[i].last_index > 0)
        h->files[i].last_index--;
    }
  }

  ensure_items_cap(h, h->len + 1);
  char *copy = xstrdup(line);
  if (!copy)
    return;
  h->items[h->len++] = copy;
}

size_t history_len(const History *h) {
  return h ? h->len : 0;
}

const char *history_get(const History *h, size_t index) {
  if (!h || index >= h->len)
    return NULL;
  return h->items[index];
}

void history_print(const History *h, int last_n, FILE *out) {
  if (!h || !out)
    return;
  int start = 0;
  if (last_n > 0 && (size_t)last_n < h->len)
    start = (int)(h->len - (size_t)last_n);
  for (int i = start; i < (int)h->len; ++i) {
    fprintf(out, "%5d  %s\n", i + 1, h->items[i]);
  }
}

static size_t find_or_add_file(History *h, const char *path) {
  for (size_t i = 0; i < h->files_len; ++i) {
    if (strcmp(h->files[i].path, path) == 0)
      return i;
  }

  ensure_files_cap(h, h->files_len + 1);
  if (h->files_cap < h->files_len + 1) {
    return (size_t)-1;
  }
  h->files[h->files_len].path = xstrdup(path);
  h->files[h->files_len].last_index = 0;
  return h->files_len++;
}

void history_load_file(History *h, const char *path) {
  if (!h || !path)
    return;
  FILE *f = fopen(path, "r");
  if (!f)
    return;

  char line[1024];
  while (fgets(line, sizeof(line), f)) {
    size_t L = strlen(line);
    while (L > 0 && (line[L - 1] == '\n' || line[L - 1] == '\r'))
      line[--L] = '\0';
    if (L == 0)
      continue;
    history_add(h, line);
  }

  fclose(f);
}

void history_save_file(const History *h, const char *path) {
  if (!h || !path)
    return;
  FILE *f = fopen(path, "w");
  if (!f)
    return;
  for (size_t i = 0; i < h->len; ++i) {
    fprintf(f, "%s\n", h->items[i]);
  }
  fclose(f);
}

void history_append_file(History *h, const char *path) {
  if (!h || !path)
    return;
  FILE *f = fopen(path, "a");
  if (!f)
    return;

  size_t idx = find_or_add_file(h, path);
  size_t start = 0;
  if (idx != (size_t)-1)
    start = h->files[idx].last_index;

  for (size_t i = start; i < h->len; ++i) {
    fprintf(f, "%s\n", h->items[i]);
  }

  fclose(f);
  if (idx != (size_t)-1)
    h->files[idx].last_index = h->len;
}
