#include "ctx.h"
#include "sound.h"

extern SndVoice D_800E08B0_sndVoices[24];
extern SndCtl D_800F7680_sndCtl;

u8 Snd_AllocSEVoice_8009DD80(u8 group, u8 priority) {
    SndCtl *g;
    u16 i;
    u16 j;
    u16 min;
    u16 found;
    u16 age;
    u16 y;
    u16 w;
    u8 idx;

    // group doubles as the return value: the chosen voice index (0xFF when the SE voice limit is reached and no SE voice can be taken at this priority)
    // goto end: a plain return in place of these jumps becomes its own jr ra instead of the shared exit; needed for the byte match
    found = 0;
    g = &D_800F7680_sndCtl;
    min = 0x18;

    if (group != 0) {
        for (i = 0; i < 0x18; i++) {
            if (D_800E08B0_sndVoices[i].isSE == 1 && D_800E08B0_sndVoices[i].seGroup == group) {
                for (j = 0; j < 0x18; j++) {
                    if (D_800E08B0_sndVoices[i].age < D_800E08B0_sndVoices[j].age && D_800E08B0_sndVoices[i].age != 0x40) {
                        D_800E08B0_sndVoices[j].age = D_800E08B0_sndVoices[j].age - 1;
                    }
                }

                group = i;
                g->voices--;
                goto end;
            }
        }
    }

    if (g->seVoices >= g->seVoiceMax) {
        for (j = 0; j < 0x18; j++) {
            for (i = 0; i < 0x18; i++) {
                if (D_800E08B0_sndVoices[i].isSE == 1) {
                    age = D_800E08B0_sndVoices[i].age;
                    if (age >= j && age < min) {
                        min = age;
                        found = i;
                    }
                }
            }

            if (priority >= D_800E08B0_sndVoices[found].sePriority) {
                for (j = 0; j < 0x18; j++) {
                    w = D_800E08B0_sndVoices[j].age;
                    if (min < w && w != 0xFFFF) {
                        D_800E08B0_sndVoices[j].age = w - 1;
                    }
                }

                group = found;
                g->voices--;
                goto end;
            }

            min = 0x18;
        }

        group = 0xFF;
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
        if (D_800E08B0_sndVoices[g->allocCursor].active == 0) {
            g->seVoices++;
            group = g->allocCursor;
            goto end;
        }
    }

    for (i = 0; i < 0x18; i++) {
        if (D_800E08B0_sndVoices[i].released == 1 && D_800E08B0_sndVoices[i].isSE != 1) {
            for (j = i; j < 0x18; j++) {
                if (D_800E08B0_sndVoices[j].released == 1 && D_800E08B0_sndVoices[j].isSE != 1 && D_800E08B0_sndVoices[j].age < min) {
                    min = D_800E08B0_sndVoices[j].age;
                    group = j;
                }
            }

            goto shift;
        }
    }

    for (i = 0; i < 0x18; i++) {
        if (D_800E08B0_sndVoices[i].isSE != 1 && D_800E08B0_sndVoices[i].age < min) {
            min = D_800E08B0_sndVoices[i].age;
            group = i;
        }
    }
shift:
    for (j = 0; j < 0x18; j++) {
        y = D_800E08B0_sndVoices[j].age;
        if (min < y && y != 0xFFFF) {
            D_800E08B0_sndVoices[j].age = y - 1;
        }
    }

    g->seVoices++;
    g->voices--;
end:
    return group;
}
