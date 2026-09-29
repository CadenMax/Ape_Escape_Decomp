#include "ctx.h"

typedef struct Arg {
    s16 unk0;
    s16 unk2;
    s16 unk4;
} Arg;

typedef struct Entity {
    u8 pad0[0xE];
    s16 unkE;
    u8 pad10[0x8];
    u16 unk18;
    u8 pad1A[0x1E];
} Entity;

typedef struct Obj {
    u8 pad0[0x16];
    u16 unk16;
    u8 pad18[0x8];
} Obj;

typedef struct Big {
    u8 pad0[0x8128];
    u16 unk8128;
    u8 pad812A[0xEA];
    Entity *unk8214;
    u8 pad8218[0x10];
    Arg *unk8228;
} Big;

typedef struct Pos {
    u8 pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
} Pos;

extern Big D_800EC410;
extern Pos D_800EC2A0_player;
extern Obj *D_800B4E24;

extern void Camera_Shake_80048A20(s32);
extern void Pad_Vibrate_8001418C(s32, s32, s32);
extern void func_8006AAC0(Entity *, s32, s32);
extern s32 func_80046638(s32, s32, s32);

s32 func_801403DC(Arg *arg0) {
    Entity *e;
    s32 unused[2];

    if (D_800EC410.unk8228->unk2 == 5) {
        return 0;
    }
    if (D_800EC410.unk8128 == 0x13) {
        return 0;
    }
    e = &D_800EC410.unk8214[arg0->unk4];
    switch (arg0->unk2) {
    case 0:
        break;
    case 1:
        arg0->unk2 = 3;
        Camera_Shake_80048A20(0);
        Pad_Vibrate_8001418C(0, 1, 3);
        e->unk18 |= 0x8000;
        if (e->unkE >= 0) {
            D_800B4E24[e->unkE].unk16 = 0;
            func_8006AAC0(e, e->unkE, 1);
        }
        break;
    case 2:
        if (func_80046638(D_800EC2A0_player.unk24, D_800EC2A0_player.unk28 + 0xA00, D_800EC2A0_player.unk2C - 0xD00) < 0x9D0) {
            if (D_800EC2A0_player.unk28 >= -0xC2F) {
                e->unk18 &= 0x7FFF;
                if (e->unkE >= 0) {
                    D_800B4E24[e->unkE].unk16 = 0xFFFF;
                }
                arg0->unk2 = 3;
            }
        }
        break;
    }
    return 0;
}
