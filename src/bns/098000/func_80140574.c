#include "ctx.h"

typedef struct Obj {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
} Obj;

typedef struct Ent38 {
    s16 x;
    s16 unk2;
    s16 z;
    s16 unk6;
    s16 unk8;
    u8 padA[0x38 - 0xA];
} Ent38;

typedef struct Glob {
    u8 pad0[0x8214];
    Ent38 *unk8214;
} Glob;

typedef struct Cam {
    u8 pad0[0x24];
    s32 x;
    s32 y;
    s32 z;
    u8 pad30[0x16];
    s16 unk46;
} Cam;

extern Glob D_800EC410;
extern Cam D_800EC2A0_player;
extern u32 func_800303E0(s32);
extern void func_80140710(s32, s32);
extern void func_801407AC(s32, s32);

s32 func_80140574(Obj *arg0) {
    Ent38 *ent;
    s32 dx, dz;

    switch (arg0->unk2) {
    case 0:
        ent = &D_800EC410.unk8214[arg0->unk4];
        dx = D_800EC2A0_player.x - ent->x;
        dz = D_800EC2A0_player.z - ent->z;
        if (func_800303E0(dx * dx + dz * dz) < ent->unk6) {
            if (D_800EC2A0_player.y - D_800EC2A0_player.unk46 > ent->unk2 - ent->unk8) {
                func_80140710(arg0->unk8, arg0->unkA);
                arg0->unk2 = 1;
            }
        }
        break;
    case 1:
        ent = &D_800EC410.unk8214[arg0->unk4];
        dx = D_800EC2A0_player.x - ent->x;
        dz = D_800EC2A0_player.z - ent->z;
        if (func_800303E0(dx * dx + dz * dz) > ent->unk6) {
            func_801407AC(arg0->unk8, arg0->unkA);
            arg0->unk2 = 0;
        }
        break;
    }
    return 0;
}
