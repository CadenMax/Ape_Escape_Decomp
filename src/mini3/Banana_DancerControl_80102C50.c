#include "ctx.h"

typedef struct {
    u8 unk244;
    u8 unk245;
} Btn;

typedef struct {
    u8 pad0[0x243];
    u8 unk243;
    Btn b[2];
    u8 unk248;
} Obj;

typedef struct {
    u8 x;
    u8 y;
} Stick;

typedef struct {
    u8 pad0[0x64];
    u16 unk64;
    u8 pad66[2];
    Stick unk68;
    u8 pad6A[2];
    Stick unk6C;
} Pad;

extern u16 D_80118CF0_dancerButtons;
extern u8 D_80118CCC_l1Held;
extern u8 D_80118CCD_r1Held;

extern void func_80107810(void *, s32, s32);
extern s32 func_8010DA90(s32, s32);
extern s32 func_8010D960(s32);
extern s32 func_8010D890(s32);
extern s32 func_801077B0(s32);
extern void Banana_DancerArmInput_80103064(Obj *, Pad *, s32, s32, s32, u16, s32);
extern u8 Banana_DancerLiftFoot_8010415C(Obj *, s32, void *);
extern void Banana_DancerBounce_80103E5C(Obj *);
extern u8 Banana_DancerJump_80103F58(Obj *, u8, void *);
extern void Banana_PadSetMotor_80101844(Pad *, s32, s32, u8, s32, s32);

void Banana_DancerControl_80102C50(Obj *o, Pad *pad) {
    u8 buf[4];
    Stick stick[2];
    u16 prev;
    u16 cur;
    s32 i;
    s32 x;
    s32 y;
    s32 a;
    s32 s;
    s32 c;
    u8 flag;

    func_80107810(buf, 0, 4);
    cur = pad->unk64;
    stick[0] = pad->unk68;
    stick[1] = pad->unk6C;
    prev = D_80118CF0_dancerButtons;
    D_80118CF0_dancerButtons = cur;
    for (i = 0; ; i++) {

        if (i >= 2) {
            goto done;
        }
        x = stick[i].x - 0x80;
        y = stick[i].y - 0x80;
        if (x * x + y * y < 0x55A) {
            y = 0;
            x = y;
        } else {
            a = func_8010DA90(y, x);
            s = func_8010D960(a) / 32;
            c = func_8010D890(a) / 32;
            x = (func_801077B0(x) > func_801077B0(s)) ? s : x;
            y = (func_801077B0(y) > func_801077B0(c)) ? c : y;
            x -= func_8010D960(a) * 37 / 4096;
            y -= func_8010D890(a) * 37 / 4096;
        }
        a = func_8010DA90(x, y);
        Banana_DancerArmInput_80103064(o, pad, i, x, y, D_80118CF0_dancerButtons, a);
    }
done:
    if ((prev & 4) && (D_80118CF0_dancerButtons & 4)) {
        D_80118CCC_l1Held = 1;
    } else {
        D_80118CCC_l1Held = 0;
    }
    if ((prev & 8) && (D_80118CF0_dancerButtons & 8)) {
        D_80118CCD_r1Held = 1;
    } else {
        D_80118CCD_r1Held = 0;
    }
    flag = D_80118CCC_l1Held && D_80118CCD_r1Held;
    switch (o->unk248) {
    case 0:
        if ((D_80118CF0_dancerButtons & 4) && o->b[0].unk245 == 0 && D_80118CCC_l1Held != 1) {
            o->b[0].unk245 = 1;
            o->unk248 = 1;
        }
        if ((D_80118CF0_dancerButtons & 8) && o->b[1].unk245 == 0 && D_80118CCD_r1Held != 1) {
            o->b[1].unk245 = 1;
            o->unk248 = 2;
        }
        Banana_DancerBounce_80103E5C(o);
        break;
    case 1:
    case 2:
        for (i = 0; i < 2; i++) {
            if (o->b[i].unk245) {
                if (o->b[i].unk244 < 4 && flag) {
                    o->b[i].unk245 = 0;
                    o->unk243 = 1;
                    o->unk248 = 3;
                } else {
                    o->unk248 = Banana_DancerLiftFoot_8010415C(o, i, buf);
                }
            }
        }
        Banana_DancerBounce_80103E5C(o);
        break;
    case 3:
        if (o->unk243) {
            o->unk248 = Banana_DancerJump_80103F58(o, flag, buf);
        }
        break;
    }
    Banana_PadSetMotor_80101844(pad, 0, 1, buf[2], buf[3], 0);
}
