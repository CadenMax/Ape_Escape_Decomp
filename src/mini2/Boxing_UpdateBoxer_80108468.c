#include "ctx.h"
#include "mini2_inline.h"

extern u16 D_800BCE04_gameFlags;
extern s16 D_800BCE28_downTimer;
extern void Boxing_UpdateTrainingTarget_8010806C(void);
extern void Boxing_UpdateBoxerControl_801067FC(SeqObj *);
extern void Boxing_PoseFromAnim_8010A720(SeqObj *, s32, s32, s32, s32, s32);
extern void Boxing_UpdateBodyPoints_8010B960(SeqObj *);
extern void Boxing_PoseFromIK_8010AD80(SeqObj *);

void Boxing_UpdateBoxer_80108468(SeqObj *o) {
    s16 t;
    s16 v;
    s16 lim;
    s32 q;
    s16 s;

    if (o->unk3A2 >= 0x14) {
        Boxing_UpdateTrainingTarget_8010806C();
    } else {
        Boxing_UpdateBoxerControl_801067FC(o);
    }
    if ((D_800BCE04_gameFlags & 0x500) == 0x100) {
        o->unk220 = 0;
        o->unk21E = 0;
        o->unk21C = 0;
        t = ((0x4000 - o->unk4C) >> 7) + 0x10;
        lim = *(u16 *)o->unk3B0 << 7;
        v = t;
        if (t >= 0x80) {
            v = 0x80;
        }
        q = (v * 6) / 5;
        o->unk3B4 += q;
        if (o->unk3B4 >= lim) {
            o->unk3B4 -= lim;
        }
        Boxing_PoseFromAnim_8010A720(o, 0, 0, 0x80, 0x800, 0);
        Boxing_UpdateBodyPoints_8010B960(o);
    } else {
        if (o->unk328 != 0) {
            if (o->unk328 > 0 && o->unk328 < D_800BCE28_downTimer) {
                o->unk328 = D_800BCE28_downTimer;
            }
            s = o->unk32A >> 9;
            if (s > 0x40) {
                s = 0x40;
            }
            if (s < 8) {
                s = 8;
            }
            o->unk334 += s;
            if (o->unk328 < 0x1F5) {
                Boxing_PoseFromAnim_8010A720(o, o->unk2, 0, o->unk6, o->unk8, o->unk362);
                Boxing_UpdateBodyPoints_8010B960(o);
                D_800BCE04_gameFlags |= 0x20;
                return;
            }
        }
        Boxing_PoseFromIK_8010AD80(o);
        Boxing_UpdateBodyPoints_8010B960(o);
    }
}
