#include "ctx.h"
#include "sound.h"

extern SndVoice D_8017DB30_sndVoices[24];
extern SndCtl D_801806C0_sndCtl;

u8 Snd_AllocSEVoice_8012F484(u8 arg0, u8 priority) {
    SndCtl *g;
    u8 i;
    u8 j;
    u8 min;
    u8 found;
    u16 x;
    u16 y;
    u16 w;
    u8 idx;

    found = 0;
    g = &D_801806C0_sndCtl;
    min = 0x18;

    if (arg0 != 0) {
        for (i = 0; i < 0x18; i++) {
            if (D_8017DB30_sndVoices[i].isSE == 1 && D_8017DB30_sndVoices[i].seGroup == arg0) {
                for (j = 0; j < 0x18; j++) {
                    if (D_8017DB30_sndVoices[i].age < D_8017DB30_sndVoices[j].age && D_8017DB30_sndVoices[i].age != 0x40) {
                        D_8017DB30_sndVoices[j].age = D_8017DB30_sndVoices[j].age - 1;
                    }
                }

                arg0 = i;
                g->voices--;
                goto end;
            }
        }
    }

    if (g->seVoices >= g->seVoiceMax) {
        for (j = 0; j < 0x18; j++) {
            for (i = 0; i < 0x18; i++) {
                if (D_8017DB30_sndVoices[i].isSE == 1) {
                    if (D_8017DB30_sndVoices[i].age >= j && D_8017DB30_sndVoices[i].age < min) {
                        min = D_8017DB30_sndVoices[i].age;
                        found = i;
                    }
                }
            }

            if (D_8017DB30_sndVoices[found].sePriority <= priority) {
                for (j = 0; j < 0x18; j++) {
                    w = D_8017DB30_sndVoices[j].age;
                    if (min < w && w != 0xFFFF) {
                        D_8017DB30_sndVoices[j].age = w - 1;
                    }
                }

                arg0 = found;
                g->voices--;
                goto end;
            }

            min = 0x18;
        }

        arg0 = 0xFF;
        goto end;
    }

    for (i = 0; i < 0x18; i++) {
        // volatile: makes the +1 below reload allocCursor instead of reusing the compared value; needed for the byte match
        if (*(volatile u8 *)&g->allocCursor < 0x17) {
            idx = g->allocCursor + 1;
        } else {
            idx = 0;
        }

        g->allocCursor = idx;
        if (D_8017DB30_sndVoices[g->allocCursor].active == 0) {
            g->seVoices++;
            arg0 = g->allocCursor;
            goto end;
        }
    }

    for (i = 0; i < 0x18; i++) {
        if (D_8017DB30_sndVoices[i].released == 1 && D_8017DB30_sndVoices[i].isSE != 1) {
            for (j = i; j < 0x18; j++) {
                if (D_8017DB30_sndVoices[j].released == 1 && D_8017DB30_sndVoices[j].isSE != 1 && D_8017DB30_sndVoices[j].age < min) {
                    min = D_8017DB30_sndVoices[j].age;
                    arg0 = j;
                }
            }

            // skips the fallback scan; a break + index test reorders the blocks, needed for the byte match
            goto shift;
        }
    }

    for (i = 0; i < 0x18; i++) {
        if (D_8017DB30_sndVoices[i].isSE != 1 && D_8017DB30_sndVoices[i].age < min) {
            min = D_8017DB30_sndVoices[i].age;
            arg0 = i;
        }
    }
shift:
    for (j = 0; j < 0x18; j++) {
        y = D_8017DB30_sndVoices[j].age;
        if (min < y && y != 0xFFFF) {
            D_8017DB30_sndVoices[j].age = y - 1;
        }
    }

    g->seVoices++;
    g->voices--;
end:
    return arg0;
}
