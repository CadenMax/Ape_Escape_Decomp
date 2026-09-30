#include "ctx.h"

typedef struct Bytes8 {
    s8 b[8];
} Bytes8;

typedef struct Model {
    u8 pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 pad30[0x60 - 0x30];
    Bytes8 unk60;
    u8 pad68[0xAF - 0x68];
    u8 unkAF;
    u8 padB0[0xBA - 0xB0];
    u8 unkBA;
    u8 padBB[1];
    s32 unkBC;
    u8 padC0[4];
} Model;

extern Model D_80143D70_bossActors[2];
extern s32 TVTower_DrawActorModel_8013E9C8(Model *, VECTOR *, s32, s32);

void TVTower_Boss_Draw_8013EBC8(void) {
    VECTOR scale;
    Model *e;
    Model *e2;
    s32 flags;
    s32 t;

    e = &D_80143D70_bossActors[0];
    e2 = &D_80143D70_bossActors[1];
    if (e->unkBA != 0) {
        return;
    }
    scale.vx = 0x1000;
    scale.vy = 0x1000;
    scale.vz = 0x1000;
    flags = 0;
    if (e->unkAF == 2) {
        t = e->unkBC & 0xF;
        if (t >= 8) {
            t = 0xF - t;
        }
        flags = (t << 4) | 0x10000;
    } else if (e->unkAF < 2) {
        t = e->unkBC & 7;
        if (t >= 4) {
            t = 7 - t;
        }
        flags = (t << 5) | 0x10000;
    }
    TVTower_DrawActorModel_8013E9C8(e, &scale, flags, 1);

    e2->unk28 = -0x1080;
    e2->unk24 = e->unk24;
    e2->unk2C = e->unk2C;
    e2->unk60 = e->unk60;
    scale.vy = 0x1000;
    *(s16 *)&e2->unk60.b[2] = 0;
    scale.vx = e->unk28 + 0x1E00;
    scale.vz = scale.vx;
    TVTower_DrawActorModel_8013E9C8(e2, &scale, 0, 0);
}
