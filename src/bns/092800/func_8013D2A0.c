#include "ctx.h"

typedef struct Obj8013D2A0 {
    s16 unk0;
    s16 unk2;
    s32 unk4;
    s32 unk8;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
} Obj8013D2A0;

typedef struct Cam8013D2A0 {
    s32 unk0[9];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
} Cam8013D2A0;

extern Cam8013D2A0 D_800EC2A0_player;
extern u8 *D_800B4E24;
extern void func_80015CE8(void *, s16);

s32 func_8013D2A0(Obj8013D2A0 *arg0) {
    s16 temp;
    s32 x;
    s32 y;
    s32 z;

    temp = arg0->unk2;
    switch (temp) {
    case 0:
        x = D_800EC2A0_player.unk24 - 0x620;
        if (x < 0) {
            x = -x;
        }
        if (x < 0x3A0) {
            y = D_800EC2A0_player.unk28 + 0xA00;
            if (y < 0) {
                y = -y;
            }
            if (y < 0x100) {
                z = D_800EC2A0_player.unk2C + 0xDC0;
                if (z < 0) {
                    z = -z;
                }
                if (z < 0x1C0) {
                    arg0->unk2 = 1;
                    func_80015CE8(D_800B4E24 + (arg0->unkC << 5), arg0->unkE);
                }
            }
        }
        break;
    case 1:
        x = D_800EC2A0_player.unk24 - 0x620;
        if (x < 0) {
            x = -x;
        }
        if (x < 0x3A0) {
            y = D_800EC2A0_player.unk28 + 0xA00;
            if (y < 0) {
                y = -y;
            }
            if (y < 0x100) {
                z = D_800EC2A0_player.unk2C + 0xDC0;
                if (z < 0) {
                    z = -z;
                }
                if (z < 0x1C0) {
                    break;
                }
            }
        }
        arg0->unk2 = 0;
        func_80015CE8(D_800B4E24 + (arg0->unkC << 5), arg0->unk10);
        break;
    }
    return 0;
}
