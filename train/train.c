/* Learns the table of nl.c from lines of "action|sentence": train FILE... > src/model_data.c. Same lines, same table.
 * Softmax regression, with mistakes and polite words added to the sentences on the way. */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../src/nl.h"

enum { LINES = 20000, EPOCHS = 60 };
static struct { int action; char text[200]; } line[LINES];
static char names[NL_MOST][24];
static float w[NL_SLOTS][NL_MOST];
static uint32_t seed = 1;
/* nl.c wants these; the trainer does not use them */
const int nl_count = 0; const char *const nl_names[1] = { "" }; const float nl_scale = 0; const int8_t nl_weights[1] = { 0 }; const char nl_words[] = "", nl_known[] = "";

static unsigned dice(unsigned n) { seed ^= seed << 13; seed ^= seed >> 17; seed ^= seed << 5; return seed % n; }

static void vary(const char *s, char *out)
{
    static const char *const before[] = { "please", "can you", "could you", "hey", "i want to", "ok", "now", "pls", "would you", "i need to", "and", "then", "hey pico", "can you please", "let me" };
    static const char *const after[] = { "please", "for me", "now", "pls", "thanks", "ok", "right now", "please now", "again please" };
    char t[400] = "";
    if (!dice(4)) strcat(strcat(t, before[dice(15)]), " ");
    strcat(t, s);
    if (!dice(6)) strcat(strcat(t, " "), after[dice(8)]);
    size_t n = strlen(t);
    if (!dice(4) && n > 6) { /* a slip of the finger */
        size_t i = 1 + dice((unsigned)n - 3);
        if (t[i] != ' ' && t[i + 1] != ' ') {
            unsigned d = dice(4);
            if (d == 0) memmove(t + i, t + i + 1, n - i);
            else if (d == 1) { char c = t[i]; t[i] = t[i + 1]; t[i + 1] = c; }
            else if (d == 2) memmove(t + i + 1, t + i, n - i + 1);
            else t[i] = (char)('a' + dice(26));
        }
    }
    snprintf(out, 400, "%s", t);
}

int main(int argc, char **argv)
{
    int lines = 0, count = 0;
    static int each[NL_MOST], order[LINES];
    const char *known = "";
    for (int f = 1; f < argc; f++) {
        if (strstr(argv[f], "known")) { known = argv[f]; continue; }
        FILE *in = fopen(argv[f], "r");
        char s[600];
        if (!in) { perror(argv[f]); return 1; }
        while (fgets(s, sizeof s, in) && lines < LINES) {
            s[strcspn(s, "\r\n")] = '\0';
            char *bar = strchr(s, '|');
            if (!bar || *s == '#') continue;
            *bar = '\0';
            int a = 0;
            while (a < count && strcmp(names[a], s)) a++;
            if (a == count) { if (count == NL_MOST) return 1; snprintf(names[count++], sizeof names[0], "%s", s); }
            line[lines].action = a; each[a]++;
            snprintf(line[lines++].text, sizeof line[0].text, "%s", bar + 1);
        }
        fclose(in);
    }
    for (int i = 0; i < lines; i++) order[i] = i;
    static float mean[NL_SLOTS][NL_MOST];
    int kept = 0;
    for (int e = 0; e < EPOCHS; e++) {
        float rate = 0.5f * (1 - (float)e / EPOCHS) + 0.02f;
        for (int i = lines - 1; i > 0; i--) { int j = (int)dice((unsigned)i + 1), t = order[i]; order[i] = order[j]; order[j] = t; }
        for (int i = 0; i < lines; i++) {
            char s[400]; uint16_t slots[NL_FEATURES], use[NL_FEATURES]; float sum[NL_MOST] = { 0 }, all = 0, top = -1e9f;
            int me = line[order[i]].action, n = 0, m;
            vary(line[order[i]].text, s);
            m = nl_features(s, slots);
            for (int k = 0; k < m; k++) if (dice(10) >= 2) use[n++] = slots[k]; /* it may not lean on one word */
            if (!n) continue;
            float norm = 1 / sqrtf((float)n);
            for (int k = 0; k < n; k++) for (int a = 0; a < count; a++) sum[a] += w[use[k]][a];
            for (int a = 0; a < count; a++) { sum[a] *= norm; if (sum[a] > top) top = sum[a]; }
            for (int a = 0; a < count; a++) all += sum[a] = expf(sum[a] - top);
            float weigh = sqrtf(70.0f / (float)each[me]); if (weigh > 2) weigh = 2;
            for (int a = 0; a < count; a++) {
                float want = a == me ? 0.95f : 0.05f / (float)(count - 1), step = rate * weigh * (want - sum[a] / all) * norm;
                for (int k = 0; k < n; k++) w[use[k]][a] += step - rate * 2e-5f * w[use[k]][a];
            }
        }
        if (e >= EPOCHS * 3 / 4) { kept++; for (int s = 0; s < NL_SLOTS; s++) for (int a = 0; a < count; a++) mean[s][a] += w[s][a]; }
    }
    /* the words that came at least twice */
    static struct { char w[20]; int n; } met[12000];
    int mets = 0;
    for (int i = 0; i < lines; i++) {
        char s[200], *save = NULL;
        snprintf(s, sizeof s, "%s", line[i].text);
        for (char *p = strtok_r(s, " .,?!'-:/", &save); p; p = strtok_r(NULL, " .,?!'-:/", &save)) {
            size_t n = strlen(p), k = 0;
            if (n < 2 || n > 14 || strspn(p, "abcdefghijklmnopqrstuvwxyz") != n) continue;
            while (k < (size_t)mets && strcmp(met[k].w, p)) k++;
            if (k == (size_t)mets && mets < 12000) snprintf(met[mets++].w, sizeof met[0].w, "%s", p);
            if (k < 12000) met[k].n++;
        }
    }
    FILE *in = fopen(known, "r");
    char word[40];
    while (in && fscanf(in, "%39s", word) == 1) /* "-opne": a slip in the sentences */
        for (int k = 0; word[0] == '-' && k < mets; k++) if (!strcmp(met[k].w, word + 1)) met[k].n = 0;
    if (in) rewind(in);
    float most = 0;
    for (int s = 0; s < NL_SLOTS; s++) {
        float mid = 0;
        for (int a = 0; a < count; a++) mid += mean[s][a] / (float)(kept * count);
        for (int a = 0; a < count; a++) { mean[s][a] = mean[s][a] / (float)kept - mid; if (fabsf(mean[s][a]) > most) most = fabsf(mean[s][a]); }
    }
    most *= 0.6f; /* the few far ones are cut, the rest is finer */
    printf("/* made by train/train.c from data/train_*.txt; do not edit */\n#include \"nl.h\"\nconst int nl_count = %d;\nconst float nl_scale = %.8ff;\nconst char *const nl_names[] = {", count, (double)(most / 127));
    for (int a = 0; a < count; a++) printf("%s\"%s\"", a ? "," : "", names[a]);
    printf("};\nconst int8_t nl_weights[] = {");
    for (int s = 0; s < NL_SLOTS; s++) { printf("\n"); for (int a = 0; a < count; a++) { float v = roundf(mean[s][a] / most * 127); printf("%d,", (int)(v > 127 ? 127 : v < -127 ? -127 : v)); } }
    printf("\n};\nconst char nl_words[] =");
    for (int some = 1; some;) { /* the most usual first; a word met once may be a slip itself */
        int best = -1;
        for (int k = 0; k < mets; k++) if (met[k].n >= 3 && (best < 0 || met[k].n > met[best].n)) best = k;
        if ((some = best >= 0)) { printf("\n\"%s \"", met[best].w); met[best].n = 0; }
    }
    printf(";\nconst char nl_known[] =");
    printf("\"\"");
    while (in && fscanf(in, "%39s", word) == 1) if (word[0] != '-') printf("\n\"%s \"", word);
    printf(";\n");
    fprintf(stderr, "%d sentences, %d actions, table %d bytes\n", lines, count, NL_SLOTS * count);
    return 0;
}
