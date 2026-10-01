#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Struct90ADC {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8[5];
    /* 0x12 */ s16 unk12;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 unk16;
} Struct90ADC;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

extern void func_8002FCE0(SVECTOR *, MATRIX *);

// Gimmick update paired with Gimmick_TouchWheelInit_80090A88: while the box is touched (contact >= 0) raises the rate unk14 by 0x60 (max 0xB4), else lets it fall back; accumulates it into count (+0x16, capped at unk6; frozen-ocean's Gimmick_CountLift reads it) and turns up to four models unk8[1..4], 0x100 apart, about x or z by sub-type 0x37-0x3A.
// It builds turn speed only while something touches its box; when released it keeps turning briefly, then winds
// count back to 0. Probably the "round handle that looks like a big
// cogwheel" turned with the Stun Club and the right stick (PAL .bin 0x2BF6EC / 0x2BF71D): that letter (message 72)
// is room 0x2A's, whose table has one TouchWheel (sub-type 0x39, models 0x2E-0x31). Room 0x08 has two (sub-types
// 0x37 / 0x3A) beside its "strange device ... Use the Stun Club to hit" letter (message 41, PAL .bin 0x2ADA08).
s32 Gimmick_TouchWheelUpdate_80090ADC(Struct90ADC *e) {
    SVECTOR rot;
    RoomObj *obj;
    s16 i;
    s16 delta;
    s32 ang;

    obj = &D_800EC410_game.roomObjs[e->unk4];
    if (obj->contact >= 0) {
        e->unk14 += 0x60;
        if (e->unk14 >= 0xB5) {
            e->unk14 = 0xB4;
        }
    } else if (e->unk14 > 0) {
        delta = (s16) (e->unk14 / 100) * 8 + 8;
        e->unk14 -= delta;
    } else if (e->unk16 > 0) {
        e->unk14 = -0x10;
    } else {
        e->unk14 = 0;
        e->unk16 = 0;
    }

    e->unk16 += e->unk14;
    if (e->unk6 < e->unk16) {
        e->unk16 = e->unk6;
    }

    for (i = 0; i < 4; i++) {
        if (e->unk8[i + 1] >= 0) {
            ang = (i << 8) + 0x80;
            rot.vz = 0;
            rot.vy = 0;
            rot.vx = 0;
            switch (e->unk8[0]) {
            case 0x38:
                rot.vx = -ang - e->unk16;
                while (rot.vx < -0x400) {
                    rot.vx += 0x400;
                }
                while (rot.vx > 0) {
                    rot.vx -= 0x400;
                }
                break;
            case 0x37:
                rot.vx = e->unk16 + ang;
                while (rot.vx > 0x400) {
                    rot.vx -= 0x400;
                }
                while (rot.vx < 0) {
                    rot.vx += 0x400;
                }
                break;
            case 0x39:
                rot.vz = -ang - e->unk16;
                while (rot.vz < -0x400) {
                    rot.vz += 0x400;
                }
                while (rot.vz > 0) {
                    rot.vz -= 0x400;
                }
                break;
            case 0x3A:
                rot.vz = e->unk16 + ang;
                while (rot.vz > 0x400) {
                    rot.vz -= 0x400;
                }
                while (rot.vz < 0) {
                    rot.vz += 0x400;
                }
                break;
            }
            func_8002FCE0(&rot, (MATRIX *)D_800B4E24_roomModels[e->unk8[i + 1]].mtx);
        }
    }
    return 0;
}
