/* Reads "intent|sentence" lines. "-" means the model must stay quiet (no action).
 * Fails when any quiet sentence runs an action, when any answer is the wrong action,
 * or when fewer than 80% of the commands are understood. */
#include <stdio.h>
#include <string.h>

#include "nl.h"

int main(void)
{
    char line[512];
    int commands = 0, right = 0, wrong = 0, quiet = 0, loud = 0;
    while (fgets(line, sizeof line, stdin)) {
        line[strcspn(line, "\n")] = '\0';
        char *bar = strchr(line, '|');
        if (!bar)
            continue;
        *bar = '\0';
        const char *got = nl_intent(bar + 1);
        if (!strcmp(line, "-")) {
            if (got) {
                loud++;
                printf("RAN %-12s <- %s\n", got, bar + 1);
            } else
                quiet++;
        } else {
            commands++;
            if (got && !strcmp(got, line))
                right++;
            else if (got) {
                wrong++;
                printf("WRONG %s (wanted %s) <- %s\n", got, line, bar + 1);
            } else
                printf("unsure (wanted %s) <- %s\n", line, bar + 1);
        }
    }
    printf("commands: %d right, %d wrong, %d unsure of %d | not commands: %d quiet, %d ran\n", right, wrong,
           commands - right - wrong, commands, quiet, loud);
    return loud || wrong || right * 100 < commands * 80;
}
