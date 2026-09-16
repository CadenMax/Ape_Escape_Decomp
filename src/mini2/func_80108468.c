#include "ctx.h"
#include "mini2_inline.h"

extern u16 D_800BCE04;
extern s16 D_800BCE28;
extern void func_8010806C(void);
extern void func_801067FC(SeqObj *);
extern void func_8010A720(SeqObj *, s32, s32, s32, s32, s32);
extern void func_8010B960(SeqObj *);
extern void func_8010AD80(SeqObj *);

void func_80108468(SeqObj *o) {
    s16 t;
    s16 v;
    s16 lim;
    s32 q;
    s16 s;

    if (o->unk3A2 >= 0x14) {
        func_8010806C();
    } else {
        func_801067FC(o);
    }
    if ((D_800BCE04 & 0x500) == 0x100) {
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
        func_8010A720(o, 0, 0, 0x80, 0x800, 0);
        func_8010B960(o);
    } else {
        if (o->unk328 != 0) {
            if (o->unk328 > 0 && o->unk328 < D_800BCE28) {
                o->unk328 = D_800BCE28;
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
                func_8010A720(o, o->unk2, 0, o->unk6, o->unk8, o->unk362);
                func_8010B960(o);
                D_800BCE04 |= 0x20;
                return;
            }
        }
        func_8010AD80(o);
        func_8010B960(o);
    }
}
