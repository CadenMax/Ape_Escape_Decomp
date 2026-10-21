#include "ctx.h"

typedef struct {
    u8 active;
    u8 pad[0x23];
} Entry;

extern Entry D_80142860_type4ELeaves[64];

Entry *ZakoAI_Type4E_ClearLeaves_8013DF48(void)
{
    Entry *entry = D_80142860_type4ELeaves;
    s32 i;

    for (i = 0; i < 64; i++, entry++) {
        entry->active = 0;
    }

    return entry;
}
