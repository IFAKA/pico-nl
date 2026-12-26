/* nl.c: a typed sentence -> the name of one picoos action. Offline: a table of small weights, no network, no text made. */
#ifndef NL_H
#define NL_H
#include <stddef.h>
#include <stdint.h>

struct nl_guess {
    const char *name;   /* the best action; "none": not an order for picoos */
    const char *second; /* the next best */
    int percent, percent2;
};
void nl_guess(const char *sentence, struct nl_guess *out);
size_t nl_ram(void);

/* the table, made by train/train.c */
enum { NL_SLOTS = 4096, NL_FEATURES = 400, NL_MOST = 64 };
extern const int nl_count;
extern const char *const nl_names[];
extern const float nl_scale;
extern const int8_t nl_weights[]; /* [slot * nl_count + action] */
extern const char nl_words[]; /* the words it has met, the most usual first, one space between */
extern const char nl_known[]; /* real words one slip away from those: not to be mended */
int nl_features(const char *sentence, uint16_t *slots); /* what a sentence is made of, as slots of the table; at most NL_FEATURES */
#endif
