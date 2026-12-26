/* nl_test < tests/cases.txt: "action|sentence" ("-" = no order). Fails under 90 % right. */
#include <stdio.h>
#include <string.h>
#include "nl.h"

int main(void)
{
    char line[256];
    int n = 0, right = 0;
    while (fgets(line, sizeof line, stdin)) {
        line[strcspn(line, "\n")] = 0;
        char *text = strchr(line, '|');
        if (!text || *line == '#')
            continue;
        *text++ = 0;
        struct nl_guess g;
        nl_guess(text, &g);
        int ok = !strcmp(line, "-") ? !strcmp(g.name, "none") || g.percent < 45 : !strcmp(g.name, line);
        n++;
        right += ok;
        if (!ok)
            printf("%-40s want %s got %s (%d%%)\n", text, line, g.name, g.percent);
    }
    printf("%d of %d right\n", right, n);
    return right * 10 < n * 9;
}
