#include "ctx.h"
#include "sound.h"

extern SndVoice D_800E08B0_sndVoices[24];
extern SndCtl D_800F7680_sndCtl;

u8 Snd_AllocVoice_8009DB94(void) {
    SndCtl *g;
    u16 i;
    u16 min;
    u16 val;
    u8 idx;

    min = 0x18;
    g = &D_800F7680_sndCtl;
    i = 0;

    do {
        // volatile: makes the +1 below reload allocCursor instead of reusing the compared value; needed for the byte match
        if (*(volatile u8 *)&g->allocCursor < 0x17) {
            idx = g->allocCursor + 1;
        } else {
            idx = 0;
        }

        g->allocCursor = idx;
        if (D_800E08B0_sndVoices[g->allocCursor].active == 0) {
            goto end;
        }

        i++;
    } while (i < 0x18);

    for (i = 0; i < 0x18; i++) {
        if (D_800E08B0_sndVoices[i].isSE == 0 && D_800E08B0_sndVoices[i].released == 1 && D_800E08B0_sndVoices[i].age < min) {
            min = D_800E08B0_sndVoices[i].age;
            g->allocCursor = i;
        }
    }

    if (min == 0x18) {
        for (i = 0; i < 0x18; i++) {
            if (D_800E08B0_sndVoices[i].isSE == 0) {
                val = D_800E08B0_sndVoices[i].age;
                if (val < min) {
                    min = val;
                    g->allocCursor = i;
                    goto found;
                }
            }
        }

        g->allocCursor = 0xFF;
        goto end;
    }

found:
    for (i = 0; i < 0x18; i++) {
        val = D_800E08B0_sndVoices[i].age;
        if (min < val) {
            D_800E08B0_sndVoices[i].age = val - 1;
        }
    }

    g->voices = g->voices - 1;
end:
    return g->allocCursor;
}
