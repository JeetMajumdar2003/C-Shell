#pragma once

#include <stddef.h>

#include "shell/completion/completion.h"
#include "shell/history/history.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Enables/disables raw mode. Safe to call multiple times. */
void line_edit_enable_raw_mode(void);
void line_edit_disable_raw_mode(void);

/* Reads a command line into `out` (NUL-terminated). Returns 1 on success, 0 on EOF.

   - Supports up/down arrow history navigation.
   - Uses `completion_on_tab()` on TAB.
   - Echoes typed characters so the caller can print "$ " before calling.
*/
int line_edit_read_command(char *out, size_t cap, History *history, CompletionState *completion);

#ifdef __cplusplus
}
#endif
