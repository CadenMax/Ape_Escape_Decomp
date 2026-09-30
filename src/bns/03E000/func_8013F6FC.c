#include "ctx.h"
#include "game.h"

typedef struct RoomObj {
    u16 unk00;
    u16 unk02;
    u16 unk04;
    u16 unk06;
    u16 unk08;
    u16 unk0A;
    s16 unk0C;
    s16 unk0E;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    u16 unk18;
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    s16 unk26;
    s16 unk28;
    s16 unk2A;
    s16 unk2C;
    s16 unk2E;
    s16 unk30;
    s16 unk32;
    s16 unk34;
    s16 unk36;
} Entry;

typedef struct Arg {
    s16 unk00;
    s16 unk02;
    s16 unk04;
    u16 unk06;
    s16 unk08;
} Arg;

extern Game D_800EC410;
extern void func_80091CE4(s32, s32, s32);

s32 func_8013F6FC(Arg *arg0) {
    Entry *e;
    u16 temp;

    e = &D_800EC410.roomObjs[arg0->unk04];
    switch (arg0->unk02) {
    case 0:
        if ((e->unk34 != 0) || (e->unk36 != 0)) {
            arg0->unk02 = 1;
            arg0->unk06 = 0;
            e->unk18 |= 0x8000;
            e->unk04 -= (s16)e->unk0A / 2;
            arg0->unk08 = 7;
        }
        break;
    case 1:
        arg0->unk06 += 0x80;
        if ((s16)arg0->unk06 >= 0x400) {
            arg0->unk06 = 0x400;
            arg0->unk02 = 2;
            switch (arg0->unk08) {
            case 6:
                temp = e->unk0A;
                e->unk0A = (s16)e->unk08 / 2;
                e->unk04 += (s16)e->unk08 / 2;
                e->unk02 += temp;
                e->unk08 = (s16)temp * 2;
                break;
            case 2:
                temp = e->unk06;
                e->unk06 = (s16)e->unk08 / 2;
                e->unk00 -= (s16)e->unk08 / 2;
                e->unk02 += temp;
                e->unk08 = (s16)temp * 2;
                break;
            case 7:
                temp = e->unk0A;
                e->unk0A = (s16)e->unk08 / 2;
                e->unk04 -= (s16)e->unk08 / 2;
                e->unk02 += temp;
                e->unk08 = (s16)temp * 2;
                break;
            case 3:
                temp = e->unk06;
                e->unk06 = (s16)e->unk08 / 2;
                e->unk00 += (s16)e->unk08 / 2;
                e->unk02 += temp;
                e->unk08 = (s16)temp * 2;
                break;
            }
            e->unk1C = 0x20;
        }
    case 2:
        func_80091CE4(arg0->unk08, e->unk0E, (s16)arg0->unk06);
        break;
    }
    return 0;
}
