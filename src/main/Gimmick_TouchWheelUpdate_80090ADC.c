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

// // Gimmick update paired with func_80090A88: while the box is touched (contact >= 0) raises the rate unk14 by 0x60 (max 0xB4), else lets it fall back; accumulates it into count (+0x16, capped at unk6; frozen-ocean's Gimmick_CountLift reads it) and turns up to four models unk8[1..4], 0x100 apart, about x or z by sub-type 0x37-0x3A.
s32 Gimmick_TouchWheelUpdate_80090ADC(Struct90ADC *arg0) {
    SVECTOR sp10;
    RoomObj *p;
    s16 i;
    s16 delta;
    s32 ang;

    p = &D_800EC410_game.roomObjs[arg0->unk4];
    if (p->contact >= 0) {
        arg0->unk14 += 0x60;
        if (arg0->unk14 >= 0xB5) {
            arg0->unk14 = 0xB4;
        }
    } else if (arg0->unk14 > 0) {
        delta = (s16) (arg0->unk14 / 100) * 8 + 8;
        arg0->unk14 -= delta;
    } else if (arg0->unk16 > 0) {
        arg0->unk14 = -0x10;
    } else {
        arg0->unk14 = 0;
        arg0->unk16 = 0;
    }

    arg0->unk16 += arg0->unk14;
    if (arg0->unk6 < arg0->unk16) {
        arg0->unk16 = arg0->unk6;
    }

    for (i = 0; i < 4; i++) {
        if (arg0->unk8[i + 1] >= 0) {
            ang = (i << 8) + 0x80;
            sp10.vz = 0;
            sp10.vy = 0;
            sp10.vx = 0;
            switch (arg0->unk8[0]) {
            case 0x38:
                sp10.vx = -ang - arg0->unk16;
                while (sp10.vx < -0x400) {
                    sp10.vx += 0x400;
                }
                while (sp10.vx > 0) {
                    sp10.vx -= 0x400;
                }
                break;
            case 0x37:
                sp10.vx = arg0->unk16 + ang;
                while (sp10.vx > 0x400) {
                    sp10.vx -= 0x400;
                }
                while (sp10.vx < 0) {
                    sp10.vx += 0x400;
                }
                break;
            case 0x39:
                sp10.vz = -ang - arg0->unk16;
                while (sp10.vz < -0x400) {
                    sp10.vz += 0x400;
                }
                while (sp10.vz > 0) {
                    sp10.vz -= 0x400;
                }
                break;
            case 0x3A:
                sp10.vz = arg0->unk16 + ang;
                while (sp10.vz > 0x400) {
                    sp10.vz -= 0x400;
                }
                while (sp10.vz < 0) {
                    sp10.vz += 0x400;
                }
                break;
            }
            func_8002FCE0(&sp10, (MATRIX *)D_800B4E24_roomModels[arg0->unk8[i + 1]].mtx);
        }
    }
    return 0;
}
