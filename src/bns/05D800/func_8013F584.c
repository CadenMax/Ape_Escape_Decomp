#include "ctx.h"

typedef struct EntA {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
} EntA;

typedef struct EntB {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10[4];
    u16 unk18;
    s16 unk1A[15];
} EntB;

typedef struct Ent {
    u8 pad0[0x16];
    u16 unk16;
    u8 pad18[8];
} Ent;

typedef struct Bss {
    u8 pad0[0x8100];
    s32 unk8100;
    u8 pad8104[0x128 - 0x104];
    u16 unk8128;
    u8 pad812A[0x158 - 0x12A];
    u16 unk8158;
    u8 pad815A[0x214 - 0x15A];
    EntB *unk8214;
    u8 pad8218[0x10];
    EntA *unk8228;
} Bss;

typedef struct Arg0 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
} Arg0;

typedef struct Cam {
    u8 pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
} Cam;

extern Bss D_800EC410;
extern Cam D_800EC2A0_player;
extern Ent *D_800B4E24;

extern void func_8004BD2C(void);
extern void EventCam_Start_8004D3BC(s32);

s32 func_8013F584(Arg0 *arg0) {
    EntA *node;
    EntB *obj;
    s16 idx;
    s16 y;
    s32 dx;
    s32 dy;
    s32 dist;
    s16 r;

    switch (arg0->unk2) {
    case 0:
        idx = arg0->unkA;
        if (idx < 0) {
            break;
        }
        node = &D_800EC410.unk8228[idx];
        obj = &D_800EC410.unk8214[node->unk4];
        dx = obj->unk0 - D_800EC2A0_player.unk24;
        y = obj->unk4;
        dy = y - D_800EC2A0_player.unk2C;
        dist = (dx * dx) + (dy * dy);
        if (arg0->unk6 == 0) {
            r = arg0->unk10;
            if (dist < (r * r)) {
                arg0->unk6 = 1;
            }
        } else {
            r = arg0->unk10;
            if ((r * r) < dist) {
                if (y < D_800EC2A0_player.unk2C) {
                    node->unk2 = 2;
                    if (obj->unkE >= 0) {
                        D_800B4E24[obj->unkE].unk16 = 0xFFFF;
                    }
                    arg0->unk2 = 1;
                }
                arg0->unk6 = 0;
            }
        }
        break;
    case 1:
        idx = arg0->unk8;
        if (idx < 0) {
            break;
        }
        node = &D_800EC410.unk8228[idx];
        if (node->unk6 == 0) {
            break;
        }
        if (D_800EC410.unk8158 != 8) {
            break;
        }
        arg0->unk2 = 2;
        arg0->unk6 = 0;
        break;
    case 2:
        if (D_800EC410.unk8158 != 0) {
            break;
        }
        idx = arg0->unkC;
        if (idx >= 0) {
            node = &D_800EC410.unk8228[idx];
            node->unk2 = 1;
            obj = &D_800EC410.unk8214[node->unk4];
            if (obj->unkE >= 0) {
                D_800B4E24[obj->unkE].unk16 = 0xFFFF;
            }
            obj->unk18 = (obj->unk18 & 0xFFF0) | 2;
        }
        idx = arg0->unkE;
        if (idx >= 0) {
            node = &D_800EC410.unk8228[idx];
            node->unk2 = 1;
            obj = &D_800EC410.unk8214[node->unk4];
            if (obj->unkE >= 0) {
                D_800B4E24[obj->unkE].unk16 = 0xFFFF;
            }
            obj->unk18 = (obj->unk18 & 0xFFF0) | 2;
        }
        idx = arg0->unkA;
        if (idx >= 0) {
            node = &D_800EC410.unk8228[idx];
            node->unk2 = 5;
        }
        func_8004BD2C();
        arg0->unk2 = 3;
        if (D_800EC410.unk8128 != 0x13) {
            EventCam_Start_8004D3BC(0);
            D_800EC410.unk8100 = 7;
        }
        break;
    }
    return 0;
}
