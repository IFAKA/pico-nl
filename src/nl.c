/* See nl.h. A sentence is taken apart into its words, pairs of words and pieces of words (so a typing mistake still leaves
 * most of the pieces); each falls into a slot of the table, and the weights there vote for the actions. */
#include <math.h>
#include <string.h>

#include "nl.h"

enum { WORDS = 40, WORD = 20 };

static uint32_t mix(uint32_t h, const char *s, size_t n)
{
    while (n--)
        h = (h ^ (unsigned char)*s++) * 16777619u;
    return h;
}

static int add(uint16_t *slots, int n, uint32_t h)
{
    uint16_t slot = (uint16_t)((h ^ h >> 15) % NL_SLOTS);
    for (int i = 0; i < n; i++)
        if (slots[i] == slot)
            return n;
    if (n < NL_FEATURES)
        slots[n++] = slot;
    return n;
}

/* Names, numbers and addresses are all different: only their kind counts. */
static void kind(char *w)
{
    static const char *const ends[] = { ".com", ".org", ".net", ".io", ".es", ".ar", ".uk", ".de", ".fr", ".it", ".edu", ".gov", ".tv", ".dev", ".eu", ".cc" };
    size_t n = strlen(w), digits = strspn(w, "0123456789");
    const char *dot = strchr(w, '.');
    if (strchr(w, '@')) {
        strcpy(w, "@");
    } else if (!strncmp(w, "http", 4) || !strncmp(w, "www", 3)) {
        strcpy(w, "SITE");
    } else if (digits && digits < n && strchr(w, ':')) {
        strcpy(w, "TIME");
    } else if (digits == n) {
        strcpy(w, "#");
    } else if (digits && (!strcmp(w + digits, "am") || !strcmp(w + digits, "pm"))) {
        strcpy(w, "TIME");
    } else if (digits && strlen(w + digits) < 5) {
        memmove(w + 1, w + digits, n - digits + 1); /* 10m, 3rd */
        w[0] = '#';
    } else if (dot && dot > w && dot[1]) {
        int site = 0;
        for (size_t i = 0; i < sizeof ends / sizeof *ends; i++)
            site |= strstr(w, ends[i]) != NULL;
        strcpy(w, site ? "SITE" : "FILE");
    }
}

int nl_features(const char *s, uint16_t *slots)
{
    static char word[WORDS + 2][WORD];
    int words = 1, n = 0;
    strcpy(word[0], "^");
    while (*s && words <= WORDS) {
        size_t len = 0;
        for (; *s && *s != ' '; s++) {
            char c = *s >= 'A' && *s <= 'Z' ? (char)(*s + 32) : *s;
            if (c == '-' || c == '/' || c == ',' || (strchr("?!;\"()'", c)) || (c == '.' && (!s[1] || s[1] == ' '))) {
                if ((c == '-' || c == '/' || c == ',') && len)
                    break;
                continue;
            }
            if (len + 1 < WORD)
                word[words][len++] = c;
        }
        if (*s)
            s++;
        word[words][len] = '\0';
        if (len)
            kind(word[words++]);
    }
    strcpy(word[words++], "$");
    for (int i = 1; i < words; i++) {
        size_t len = strlen(word[i]), before = strlen(word[i - 1]);
        n = add(slots, n, mix(1u, word[i], len));
        n = add(slots, n, mix(mix(2u, word[i - 1], before) * 31, word[i], len));
        if (i > 1)
            n = add(slots, n, mix(mix(3u, word[i - 2], strlen(word[i - 2])) * 31, word[i], len));
        if (len < 3 || word[i][0] < 'a')
            continue;
        char edged[WORD + 2] = "<";
        strcat(edged, word[i]);
        strcat(edged, ">");
        for (size_t k = 3; k <= 5; k++)
            for (size_t j = 0; j + k <= len + 2; j++)
                n = add(slots, n, mix(3u + (uint32_t)k, edged + j, k));
    }
    return n;
}

void nl_guess(const char *sentence, struct nl_guess *out)
{
    static uint16_t slots[NL_FEATURES];
    int32_t sum[NL_MOST] = { 0 };
    int n = nl_features(sentence, slots), best = 0, next = 0;
    for (int i = 0; i < n; i++)
        for (int a = 0; a < nl_count; a++)
            sum[a] += nl_weights[slots[i] * nl_count + a];
    float scale = n ? nl_scale / sqrtf((float)n) : 0, all = 0;
    for (int a = 1; a < nl_count; a++)
        if (sum[a] > sum[best])
            next = best, best = a;
        else if (sum[a] > sum[next] || next == best)
            next = a;
    for (int a = 0; a < nl_count; a++)
        all += expf((float)(sum[a] - sum[best]) * scale);
    out->name = nl_names[best];
    out->second = nl_names[next];
    out->percent = (int)(100 / all);
    out->percent2 = (int)(100 * expf((float)(sum[next] - sum[best]) * scale) / all);
}

size_t nl_ram(void)
{
    return (WORDS + 2) * WORD + NL_FEATURES * sizeof(uint16_t);
}
