#include "ctx.h"

typedef struct Frame {
    u16 unk0;
    u16 unk2;
} Frame;

typedef struct Entity {
    char pad0[0x44];
    s16 unk44;
    s16 unk46;
    char pad48[0x5C - 0x48];
    u16 unk5C;
    char pad5E[0x7C - 0x5E];
    u8 unk7C;
    u8 unk7D;
    u8 unk7E;
    u8 unk7F;
    u8 unk80;
    char pad81[0x88 - 0x81];
    Frame *unk88;
    char pad8C[0xA0 - 0x8C];
    s16 unkA0;
    char padA2[0xC8 - 0xA2];
    u8 unkC8;
    char padC9[0xE0 - 0xC9];
    u32 unkE0;
} Entity;

extern u32 D_80142CA0[];

extern void func_80058658(Entity *, s32);
extern void func_8005868C(Entity *, s32);
extern void func_8013D72C(Entity *);
extern void func_8013D7FC(Entity *);
extern u8 func_8008850C(s32, s32, void *);
extern s32 Obj_Countdown_800558AC(Entity *, s32);
extern s32 Player_WithinXZ_80057114(u32, u32, s32);
extern void Sound_PlaySE_800878D0(s32);

void func_8013D884(Entity *arg0) {
    u16 temp;

    if (!((arg0->unkE0 >> 3) & 1)) {
        arg0->unk44 = 1;
        arg0->unk46 = -0x64;
        arg0->unkC8 = 0x19;
        arg0->unkA0 = 0;
        arg0->unkE0 = (arg0->unkE0 & ~0x1000) | 0x200;
        func_80058658(arg0, 0);
        func_8005868C(arg0, 1);
        func_8013D72C(arg0);
        arg0->unk7C = func_8008850C(0x70B5, 0x1F40, D_80142CA0);
        arg0->unk7F = 0;
        arg0->unk5C = arg0->unk88->unk0;
        arg0->unkE0 |= 8;
    }
    switch (arg0->unk80) {
    case 1:
        func_8013D7FC(arg0);
        break;
    case 2:
        if (arg0->unk5C >= arg0->unk88[arg0->unk7F].unk2) {
            arg0->unk80 = 3;
            arg0->unk7F = 2;
            arg0->unk5C = arg0->unk88[2].unk0;
            Obj_Countdown_800558AC(arg0, 0xF0);
        }
        break;
    case 3:
        if (Obj_Countdown_800558AC(arg0, -1) == 0) {
            if (Player_WithinXZ_80057114(D_80142CA0[0], D_80142CA0[2], 0x600) == 0) {
                arg0->unk80 = 4;
                arg0->unk7F = 1;
                arg0->unk5C = arg0->unk88[1].unk2 - 2;
                func_8013D72C(arg0);
                Sound_PlaySE_800878D0(0xAD);
            }
        }
        break;
    case 4:
        temp = arg0->unk5C - 2;
        arg0->unk5C = temp;
        if (arg0->unk88[arg0->unk7F].unk0 >= temp) {
            arg0->unk80 = 1;
            arg0->unk7F = 0;
            arg0->unk5C = arg0->unk88[0].unk0;
            arg0->unk7C = func_8008850C(0x70B5, 0x1F40, D_80142CA0);
        }
        break;
    }
}
