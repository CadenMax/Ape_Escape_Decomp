#include "ctx.h"
#include "sound.h"

typedef struct StructE1934 {
    u8 pad0[4];
    s16 unk4;
    u8 pad6[0xA];
} StructE1934;

typedef struct StructB4EA0 {
    u8 pad0[0xA];
    u8 unkA;
} StructB4EA0;

extern SndSeq D_800F5B80[];
extern SndVoice D_800E08B0[];
extern StructE1934 *D_800E1934;
extern StructB4EA0 *D_800B4EA0;
extern u8 *D_800E1914;

extern s16 Snd_CalcPitch_8009E674(s32, s32, s32, s32, s32);

void Snd_EvPitchBend_800A0130(u8 arg0) {
    SndSeq *sp;
    SndVoice *ep;
    StructE1934 *tp;
    s16 res;
    u16 i;

    sp = D_800F5B80;
    sp += arg0;
    D_800B4EA0->unkA = D_800E1914[sp->pos + 1];
    for (i = 0; i < 0x18; i++) {
        ep = D_800E08B0 + i;
        if (ep->midiCh == (sp->status & 0xF) && ep->bank == sp->bank &&
            ep->seq == arg0 && ep->active == 1) {
            res = Snd_CalcPitch_8009E674((u8)ep->root, (u8)ep->note, (s8)ep->fine,
                                D_800B4EA0->unkA, (u8)ep->bendRange);
            tp = D_800E1934;
            tp += i;
            tp->unk4 = res;
            ep->bend = D_800E1914[sp->pos + 1];
        }
    }
    sp->pos += 2;
}
