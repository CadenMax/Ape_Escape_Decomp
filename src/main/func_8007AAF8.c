#include "ctx.h"

typedef struct Vec3s16 {
    s16 x;
    s16 y;
    s16 z;
} Vec3s16;

typedef struct Struct800EC2C4 {
    s32 x;
    s32 y;
    s32 z;
    u8 pad0C[0x30];
    Vec3s16 unk3C;
} Struct800EC2C4;

typedef struct Struct800EC2A0 {
    u8 pad00[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
} Struct800EC2A0;

typedef struct Struct800EC410 {
    u8 pad0[0x8128];
    u16 unk8128;
    u16 unk812A;
    u16 unk812C;
    u8 pad812E[0x8260 - 0x812E];
    Vec3s16 unk8260;
    u16 pad8266;
    Vec3s16 unk8268;
} Struct800EC410;

typedef struct Struct800F51E0 {
    u8 pad0[0xA0];
    u8 unkA0;
    u8 unkA1;
    u8 unkA2;
} Struct800F51E0;

extern Struct800EC2C4 D_800EC2C4;
extern u8 D_800EC2BC;
extern Struct800EC410 D_800EC410;
extern Struct800F51E0 D_800F51E0_gadgets;
extern u8 D_800E69D6;

extern Vec3s16 *func_8007CE5C(void *, Vec3s16 *, s32);
extern void func_80030200(Vec3s16 *, Vec3s16 *);
extern void func_80085700(void *, Vec3s16 *, s32);

void func_8007AAF8(void) {
    Vec3s16 sp10;
    Vec3s16 sp18;
    s32 mode;
    Vec3s16 *temp;
    Struct800EC2A0 *p;

    mode = 1;
    switch (D_800F51E0_gadgets.unkA0) {
    case 1:
        if (D_800F51E0_gadgets.unkA1 != 0) {
            mode = 2;
            if (D_800EC410.unk812C != 0x20 && D_800EC410.unk8128 != 0x13) {
                D_800F51E0_gadgets.unkA1--;
            }
        }
        break;
    case 2:
        if (D_800F51E0_gadgets.unkA2 != 0) {
            mode = 3;
            if (D_800EC410.unk812C != 0x20 && D_800EC410.unk8128 != 0x13) {
                D_800F51E0_gadgets.unkA2--;
            }
        }
        break;
    }
    if (D_800E69D6 == 1) {
        sp18.x = D_800EC410.unk8268.x - D_800EC410.unk8260.x;
        sp18.y = D_800EC410.unk8268.y - D_800EC410.unk8260.y;
        sp18.z = D_800EC410.unk8268.z - D_800EC410.unk8260.z;
        func_80030200(&sp18, &sp18);
        func_80085700(&D_800EC2BC, &sp18, mode);
    } else {
        temp = func_8007CE5C(&D_800EC2C4, &D_800EC2C4.unk3C, 0x190);
        if (temp != 0) {
            p = (Struct800EC2A0 *)((u8 *)&D_800EC2C4 - 0x24);
            sp10.x = temp->x - p->unk24;
            sp10.y = temp->y - p->unk28;
            sp10.z = temp->z - p->unk2C;
            func_80030200(&sp10, &sp10);
            func_80085700((u8 *)&D_800EC2C4 - 8, &sp10, mode);
        } else {
            func_80085700((u8 *)&D_800EC2C4 - 8, &D_800EC2C4.unk3C, mode);
        }
    }
}
