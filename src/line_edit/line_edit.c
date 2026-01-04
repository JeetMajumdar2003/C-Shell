#include "shell/line_edit/line_edit.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <termios.h>
#include <unistd.h>

static struct termios g_orig_termios;
static int g_raw_enabled = 0;

void line_edit_disable_raw_mode(void) {
  if (g_raw_enabled) {
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &g_orig_termios);
    g_raw_enabled = 0;
  }
}

void line_edit_enable_raw_mode(void) {
  if (g_raw_enabled)
    return;
  if (tcgetattr(STDIN_FILENO, &g_orig_termios) != 0)
    return;

  struct termios raw = g_orig_termios;
  /* Read keypresses immediately, and don't let the terminal echo them.
     We'll echo characters ourselves so the tester sees "$ ech" etc. */
  raw.c_lflag &= (tcflag_t) ~(ICANON | ECHO);
  raw.c_iflag &= (tcflag_t) ~(IXON | ICRNL);
  raw.c_cc[VMIN] = 1;
  raw.c_cc[VTIME] = 0;

  if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw) == 0) {
    g_raw_enabled = 1;
    atexit(line_edit_disable_raw_mode);
  }
}

static void erase_displayed(size_t *len) {
  while (*len > 0) {
    fputs("\b \b", stdout);
    (*len)--;
  }
}

int line_edit_read_command(char *out, size_t cap, History *history, CompletionState *completion) {
  size_t len = 0;
  if (cap == 0)
    return 0;
  out[0] = '\0';

  int hist_pos = (int)history_len(history);

  while (1) {
    int c = getchar();
    if (c == EOF)
      return 0;

    if (c == '\r' || c == '\n') {
      fputc('\n', stdout);
      out[len] = '\0';
      completion->tab_was_pressed_once = 0;
      return 1;
    }

    if (c == 27) {
      int c2 = getchar();
      if (c2 == '[') {
        int c3 = getchar();
        if (c3 == 'A') {
          /* Up arrow */
          if (history_len(history) == 0) {
            fputc('\x07', stdout);
            continue;
          }
          if (hist_pos > 0)
            hist_pos--;

          erase_displayed(&len);
          out[0] = '\0';

          const char *s = history_get(history, (size_t)hist_pos);
          if (s) {
            size_t sl = strlen(s);
            size_t copy = sl < cap - 1 ? sl : cap - 1;
            memcpy(out, s, copy);
            len = copy;
            out[len] = '\0';
            fwrite(out, 1, len, stdout);
          }
          completion->tab_was_pressed_once = 0;
          continue;
        }
        if (c3 == 'B') {
          /* Down arrow */
          int hlen = (int)history_len(history);
          if (hist_pos < hlen)
            hist_pos++;

          erase_displayed(&len);
          out[0] = '\0';

          if (hist_pos < hlen) {
            const char *s = history_get(history, (size_t)hist_pos);
            if (s) {
              size_t sl = strlen(s);
              size_t copy = sl < cap - 1 ? sl : cap - 1;
              memcpy(out, s, copy);
              len = copy;
              out[len] = '\0';
              fwrite(out, 1, len, stdout);
            }
          }
          completion->tab_was_pressed_once = 0;
          continue;
        }
      }
      /* unknown sequence */
      continue;
    }

    if (c == '\t') {
      completion_on_tab(out, &len, cap, completion);
      hist_pos = (int)history_len(history);
      continue;
    }

    if (c == 127 || c == 8) {
      if (len > 0) {
        len--;
        out[len] = '\0';
        fputs("\b \b", stdout);
      }
      completion->tab_was_pressed_once = 0;
      hist_pos = (int)history_len(history);
      continue;
    }

    if (isprint((unsigned char)c) || c == ' ') {
      if (len + 1 < cap) {
        out[len++] = (char)c;
        out[len] = '\0';
        fputc(c, stdout);
      }
      completion->tab_was_pressed_once = 0;
      hist_pos = (int)history_len(history);
      continue;
    }
  }
}
