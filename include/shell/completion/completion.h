#pragma once

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct CompletionState {
  char last_tab_buf[1024];
  size_t last_tab_len;
  int tab_was_pressed_once;
} CompletionState;

void completion_state_init(CompletionState *s);

/* Mutates `buf`/`len` by performing a completion action and prints any UI
   output to stdout (including bell, match lists, prompt re-printing).

  Current behavior matches the feature stages implemented in your
   original monolithic main.c:
   - Only completes the first token (before whitespace)
   - Builtins completion prefers a unique match among: echo, exit, history
   - Otherwise scans PATH for executables starting with prefix
*/
void completion_on_tab(char *buf, size_t *len, size_t cap, CompletionState *state);

#ifdef __cplusplus
}
#endif
