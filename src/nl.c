#include <stdint.h>

#include "model_data.h"
#include "nl.h"
#include "tinycue.h"

static struct {
    tcue_model model;
    tcue_result result;
    int ready;
    uint8_t scratch[16384] __attribute__((aligned(8)));
} nl;

size_t nl_ram(void)
{
    return sizeof nl;
}

const char *nl_intent(const char *sentence)
{
    if (!nl.ready) {
        if (tcue_init(&nl.model, tcue_model_data, tcue_model_data_len) != TCUE_OK
            || tcue_scratch_size(&nl.model) > sizeof nl.scratch)
            return NULL;
        nl.ready = 1;
    }
    if (tcue_parse(&nl.model, sentence, &nl.result, nl.scratch, sizeof nl.scratch) != TCUE_OK)
        return NULL;
    if (nl.result.unsure || nl.result.is_none)
        return NULL;
    return nl.result.command;
}
