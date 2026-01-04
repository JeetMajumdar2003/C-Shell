#pragma once

#include <stddef.h>
#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct HistoryFilePos {
  char *path;
  size_t last_index;
} HistoryFilePos;

typedef struct History {
  char **items;
  size_t len;
  size_t cap;
  size_t max;

  HistoryFilePos *files;
  size_t files_len;
  size_t files_cap;
} History;

void history_init(History *h, size_t max_entries);
void history_free(History *h);

void history_add(History *h, const char *line);

size_t history_len(const History *h);
const char *history_get(const History *h, size_t index);

void history_print(const History *h, int last_n, FILE *out);

void history_load_file(History *h, const char *path);
void history_save_file(const History *h, const char *path);
void history_append_file(History *h, const char *path);

#ifdef __cplusplus
}
#endif
