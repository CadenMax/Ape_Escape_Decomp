#include "ctx.h"
#include "sound.h"

extern SndVoice D_8016E370_sndVoices[24];
extern SndCtl D_80170F00_sndCtl;

u8 Snd_AllocVoice_80123780(void) {
    SndCtl *g;
    u8 i;
    u8 min;
    u16 val;
    u8 idx;

    min = 0x18;
    g = &D_80170F00_sndCtl;
    i = 0;

    do {
        // volatile: makes the +1 below reload allocCursor instead of reusing the compared value; needed for the byte match
        if (*(volatile u8 *)&g->allocCursor < 0x17) {
            idx = g->allocCursor + 1;
        } else {
            idx = 0;
        }

        g->allocCursor = idx;
        if (D_8016E370_sndVoices[g->allocCursor].active == 0) {
            goto end;
        }

        i++;
    } while (i < 0x18);

    for (i = 0; i < 0x18; i++) {
        if (D_8016E370_sndVoices[i].isSE == 0 && D_8016E370_sndVoices[i].released == 1 && D_8016E370_sndVoices[i].age < min) {
            min = (u8)D_8016E370_sndVoices[i].age;
            g->allocCursor = i;
        }
    }

    // goto found skips the not-found case (a break plus an i == 0x18 test costs a compare), and goto end
    // shares the exit (a return there becomes its own epilogue); both needed for the byte match
    if (min == 0x18) {
        for (i = 0; i < 0x18; i++) {
            if (D_8016E370_sndVoices[i].isSE == 0) {
                if (D_8016E370_sndVoices[i].age < min) {
                    min = (u8)D_8016E370_sndVoices[i].age;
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
        val = D_8016E370_sndVoices[i].age;
        if (min < val) {
            D_8016E370_sndVoices[i].age = val - 1;
        }
    }

    g->voices = g->voices - 1;
end:
    return g->allocCursor;
}
