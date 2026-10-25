#include "ctx.h"

typedef struct {
    u8 pos;                             // foot-lift table position (LiftFoot Seq.pos)
    u8 mode;                            // foot-lift state, 1 start / 2 running / 0 idle (LiftFoot Seq.mode)
} Btn;

typedef struct {
    u8 pad0[0x243];
    u8 jumpMode;                        // 0 idle, 1 start, 2 running (Banana_DancerJump_80103F58)
    Btn b[2];
    u8 move;                            // 0 none, 1 lift foot 0, 2 lift foot 1, 3 jump
} Obj;

typedef struct {
    u8 x;
    u8 y;
} Stick;

typedef struct {
    u8 pad0[0x64];
    u16 held;                           // port 1 buttons down, PAD_* bits
    u8 pad66[2];
    Stick leftStick;                    // port 1 left stick (lx, ly); moves pom-pom 0
    u8 pad6A[2];
    Stick rightStick;                   // port 1 right stick (rx, ry); moves pom-pom 1
} Pad;

extern u16 D_80118CF0_dancerButtons;
extern u8 D_80118CCC_l1Held;
extern u8 D_80118CCD_r1Held;

extern void func_80107810(void *, s32, s32);
extern s32 ratan2(s32, s32);
extern s32 rcos(s32);
extern s32 rsin(s32);
extern s32 func_801077B0(s32);
extern void Banana_DancerArmInput_80103064(Obj *o, void *pad, s32 idx, s32 x, s32 y, s32 unused, s32 ang);
extern s32 Banana_DancerLiftFoot_8010415C(Obj *o, s32 i, u8 *out);
extern void Banana_DancerBounce_80103E5C(Obj *);
extern u8 Banana_DancerJump_80103F58(Obj *o, u8 flag, u8 *pkt);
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
    cur = pad->held;
    stick[0] = pad->leftStick;
    stick[1] = pad->rightStick;
    prev = D_80118CF0_dancerButtons;
    D_80118CF0_dancerButtons = cur;

    for (i = 0; ; i++) {

        if (i >= 2) {
            // goto done, not break or a for condition: either one lets loop.c treat this as a loop; needed for the byte match
            goto done;
        }

        x = stick[i].x - 0x80;
        y = stick[i].y - 0x80;
        if (x * x + y * y < 0x55A) {
            y = 0;
            x = y;
        } else {
            a = ratan2(y, x);
            s = rcos(a) / 32;
            c = rsin(a) / 32;
            x = (func_801077B0(x) > func_801077B0(s)) ? s : x;
            y = (func_801077B0(y) > func_801077B0(c)) ? c : y;
            x -= rcos(a) * 37 / 4096;
            y -= rsin(a) * 37 / 4096;
        }

        a = ratan2(x, y);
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

    switch (o->move) {
    case 0:
        if ((D_80118CF0_dancerButtons & 4) && o->b[0].mode == 0 && D_80118CCC_l1Held != 1) {
            o->b[0].mode = 1;
            o->move = 1;
        }

        if ((D_80118CF0_dancerButtons & 8) && o->b[1].mode == 0 && D_80118CCD_r1Held != 1) {
            o->b[1].mode = 1;
            o->move = 2;
        }

        Banana_DancerBounce_80103E5C(o);
        break;
    case 1:
    case 2:
        for (i = 0; i < 2; i++) {
            if (o->b[i].mode) {
                if (o->b[i].pos < 4 && flag) {
                    o->b[i].mode = 0;
                    o->jumpMode = 1;
                    o->move = 3;
                } else {
                    o->move = Banana_DancerLiftFoot_8010415C(o, i, buf);
                }
            }
        }

        Banana_DancerBounce_80103E5C(o);
        break;
    case 3:
        if (o->jumpMode) {
            o->move = Banana_DancerJump_80103F58(o, flag, buf);
        }
        break;
    }

    Banana_PadSetMotor_80101844(pad, 0, 1, buf[2], buf[3], 0);
}
