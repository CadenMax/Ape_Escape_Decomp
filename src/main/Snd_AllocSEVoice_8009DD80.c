#include "ctx.h"
#include "sound.h"

extern SndVoice D_800E08B0_sndVoices[24];
extern SndCtl D_800F7680_sndCtl;

u8 Snd_AllocSEVoice_8009DD80(u8 arg0, u8 arg1) {
    SndCtl *g;
    u16 i;
    u16 j;
    u16 min;
    u16 found;
    u16 x;
    u16 y;
    u16 w;
    u8 idx;

    found = 0;
    g = &D_800F7680_sndCtl;
    min = 0x18;
    if (arg0 != 0) {
        for (i = 0; i < 0x18; i++) {
            if (D_800E08B0_sndVoices[i].isSE == 1 && D_800E08B0_sndVoices[i].seGroup == arg0) {
                for (j = 0; j < 0x18; j++) {
                    if (D_800E08B0_sndVoices[i].age < D_800E08B0_sndVoices[j].age && D_800E08B0_sndVoices[i].age != 0x40) {
                        D_800E08B0_sndVoices[j].age = D_800E08B0_sndVoices[j].age - 1;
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
                if (D_800E08B0_sndVoices[i].isSE == 1) {
                    x = D_800E08B0_sndVoices[i].age;
                    if (x >= j && x < min) {
                        min = x;
                        found = i;
                    }
                }
            }
            if (arg1 >= D_800E08B0_sndVoices[found].sePriority) {
                for (j = 0; j < 0x18; j++) {
                    w = D_800E08B0_sndVoices[j].age;
                    if (min < w && w != 0xFFFF) {
                        D_800E08B0_sndVoices[j].age = w - 1;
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
        if (*(volatile u8 *)&g->allocCursor < 0x17) {
            idx = *(volatile u8 *)&g->allocCursor + 1;
        } else {
            idx = 0;
        }
        g->allocCursor = idx;
        if (D_800E08B0_sndVoices[g->allocCursor].active == 0) {
            arg0 = *(volatile u8 *)&g->allocCursor;
            g->seVoices++;
            goto end;
        }
    }
    for (i = 0; i < 0x18; i++) {
        if (D_800E08B0_sndVoices[i].released == 1 && D_800E08B0_sndVoices[i].isSE != 1) {
            for (j = i; j < 0x18; j++) {
                if (D_800E08B0_sndVoices[j].released == 1 && D_800E08B0_sndVoices[j].isSE != 1 && D_800E08B0_sndVoices[j].age < min) {
                    min = D_800E08B0_sndVoices[j].age;
                    arg0 = j;
                }
            }
            goto shift;
        }
    }
    for (i = 0; i < 0x18; i++) {
        if (D_800E08B0_sndVoices[i].isSE != 1 && D_800E08B0_sndVoices[i].age < min) {
            min = D_800E08B0_sndVoices[i].age;
            arg0 = i;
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
    return arg0;
}
