#include "ctx.h"

typedef struct {
    u8 pad0[0xC];
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    s16 unk18;
    u8 pad1A[2];
} E;

typedef struct {
    s16 a;
    s16 b;
} P;

extern s16 D_800BCE74_listenerCount;
extern E D_80141D80_listeners[];
extern P D_8016F258_loopSEVoices[];
extern void Snd_SetSEVolScale_80134D18(s32, s32, s32);
extern void Snd_SetSEPitchScale_80134DA4(s32, s32);

void Ski_MixLoopSE_80112454(void) {
    s16 sel[4];
    s16 mask;
    s16 k;
    s16 j;
    s16 best;
    s16 bi;
    E *e;

    mask = 0;
    for (k = 3; k >= 0; k--) {
        best = -1;
        bi = -1;
        for (j = D_800BCE74_listenerCount - 1; j >= 0; j--) {
            if ((mask >> j) & 1) {
                continue;
            }
            if (D_80141D80_listeners[j].unkC != 0 && (u16)D_80141D80_listeners[j].unkC < (u16)best) {
                best = D_80141D80_listeners[j].unkC;
                bi = j;
            }
        }
        sel[k] = bi;
        if (bi < 0) {
            break;
        }
        mask |= 1 << bi;
    }
    for (; k >= 0; k--) {
        sel[k] = -1;
    }
    for (k = 3; k >= 0; k--) {
        if (sel[k] < 0) {
            break;
        }
        e = &D_80141D80_listeners[sel[k]];
        Snd_SetSEVolScale_80134D18(D_8016F258_loopSEVoices[k].a, e->unkE, e->unk10);
        Snd_SetSEPitchScale_80134DA4(D_8016F258_loopSEVoices[k].a, e->unk12);
        Snd_SetSEVolScale_80134D18(D_8016F258_loopSEVoices[k].b, e->unk14, e->unk16);
        Snd_SetSEPitchScale_80134DA4(D_8016F258_loopSEVoices[k].b, e->unk18);
    }
    for (; k >= 0; k--) {
        Snd_SetSEVolScale_80134D18(D_8016F258_loopSEVoices[k].a, 0, 0);
        Snd_SetSEVolScale_80134D18(D_8016F258_loopSEVoices[k].b, 0, 0);
    }
}
