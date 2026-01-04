#pragma once

#ifdef __cplusplus
extern "C" {
#endif

/* Tokenizes `cmd` in-place, honoring single/double quotes and backslash rules.
   Writes argv pointers into `argv` (pointing into `cmd`) and NULL-terminates.
   Returns argc.

   Notes:
   - Adjacent quoted/unquoted sequences are concatenated into a single token.
   - Outside quotes, backslash escapes the next character.
   - Inside double quotes, \" and \\ are treated as escapes; other backslashes are literal.
*/
int shell_parse_args_inplace(char *cmd, char *argv[], int maxargs);

#ifdef __cplusplus
}
#endif
