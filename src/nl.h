/* nl.c: a typed sentence -> the name of one shell action (tinycue, offline, no network). */
#ifndef NL_H
#define NL_H

#include <stddef.h>

/* Returns the action name (for example "wifi_state") when the model is sure, or NULL when
 * it is unsure or the sentence is not a command. Never guesses. */
const char *nl_intent(const char *sentence);
size_t nl_ram(void);

#endif
