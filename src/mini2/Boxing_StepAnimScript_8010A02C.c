#include "ctx.h"
#include "mini2_inline.h"

extern void Boxing_PoseFromAnim_8010A720(SeqObj *, s32, s32, s32, s32, s32);
extern void Boxing_UpdateBodyPoints_8010B960(SeqObj *);

static __inline__ s32 seq_step(SeqObj *o) {
    s16 v;
    s16 r;

    v = *o->unk3B8++;
    while (v < 0) {
        switch (v & 0xFF00) {
        default:
            o->unk3B8 += v;
            break;
        case 0x8100:
            o->unk3B8 -= 2;
            r = 1;
            goto out;
        case 0x8000:
            o->unk3BC = v & 0xFF;
            break;
        }
        v = *o->unk3B8++;
    }
    o->unk3B0 = D_800BCE80_anims + ((s32 *)D_800BCE80_anims)[v];
    r = 0;
out:
    return r;
}

void Boxing_StepAnimScript_8010A02C(SeqObj *o) {
    s32 lim;
    s32 d;

    d = (*(s16 *)o->unk3B8 * 6) / 5;
    lim = *(s16 *)o->unk3B0 << 7;
    o->unk3B4 += d;
    if (o->unk3B4 >= lim) {
        o->unk3B4 &= 0x7F;
        o->unk3B8++;
        if (seq_step(o)) {
            o->unk3B4 = lim - 1;
        }
    }
    o->unk220 = 0;
    o->unk21E = 0;
    o->unk21C = 0;
    Boxing_PoseFromAnim_8010A720(o, o->unk2, o->unk4, o->unk6, o->unk8, 0);
    Boxing_UpdateBodyPoints_8010B960(o);
}
