#include "ctx.h"
#include "banana.h"

extern u16 D_80118CF0_dancerButtons;
extern u8 D_80118CCC_l1Held;
extern u8 D_80118CCD_r1Held;

extern void *memset(void *, s32, s32);
extern s32 ratan2(s32, s32);
extern s32 rcos(s32);
extern s32 rsin(s32);
// Sony's abs (LIBC2), called: cc1 expands a direct abs() as its built-in, so each call
// goes through a pointer of the same type to keep the jal the shipped code has
extern s32 abs(s32);
extern void Banana_DancerArmInput_80103064(BananaDancer *o, BananaPad *pad, s32 idx, s32 x, s32 y, s32 unused, s32 ang);
extern s32 Banana_DancerLiftFoot_8010415C(BananaDancer *o, s32 i, u8 *out);
extern void Banana_DancerBounce_80103E5C(BananaDancer *);
extern u8 Banana_DancerJump_80103F58(BananaDancer *o, u8 flag, u8 *pkt);
extern void Banana_PadSetMotor_80101844(BananaPad *, s32, s32, u8, s32, s32);

void Banana_DancerControl_80102C50(BananaDancer *o, BananaPad *pad) {
    u8 buf[4];
    BananaStick stick[2];
    u16 prev;
    u16 cur;
    s32 i;
    s32 x;
    s32 y;
    s32 a;
    s32 s;
    s32 c;
    u8 flag;

    memset(buf, 0, 4);
    cur = pad->held[0];
    stick[0] = pad->leftStick[0];
    stick[1] = pad->rightStick[0];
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
            x = (((s32 (*)(s32))abs)(x) > ((s32 (*)(s32))abs)(s)) ? s : x;
            y = (((s32 (*)(s32))abs)(y) > ((s32 (*)(s32))abs)(c)) ? c : y;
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
        if ((D_80118CF0_dancerButtons & 4) && o->lift[0].mode == 0 && D_80118CCC_l1Held != 1) {
            o->lift[0].mode = 1;
            o->move = 1;
        }

        if ((D_80118CF0_dancerButtons & 8) && o->lift[1].mode == 0 && D_80118CCD_r1Held != 1) {
            o->lift[1].mode = 1;
            o->move = 2;
        }

        Banana_DancerBounce_80103E5C(o);
        break;
    case 1:
    case 2:
        for (i = 0; i < 2; i++) {
            if (o->lift[i].mode) {
                if (o->lift[i].pos < 4 && flag) {
                    o->lift[i].mode = 0;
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
