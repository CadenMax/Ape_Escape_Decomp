#include "ctx.h"

typedef struct Entity {
    u8 pad0[0x24];
    s16 unk24;
    s16 unk26;
    s16 unk28;
    u8 pad2A[0x2C - 0x2A];
    s16 unk2C;
    u8 pad2E[0x60 - 0x2E];
    s16 unk60;
    u8 pad62[0x64 - 0x62];
    s16 unk64;
    u8 pad66[0xA0 - 0x66];
    s32 unkA0;
} Entity;

typedef struct Rect {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} Rect;

extern u8 D_80143850_hitRing[];

extern void *func_800A3820(void *, int, int);
extern void Effect_SpawnRings_800702E4(Rect *, void *, int, int, Rect *);
extern void TVTower_SpawnSmoke8_8013DE24(Rect *);
extern void Sound_PlaySE_800878D0(int);

void TVTower_Boss_FireFX_80140A90(Entity *ent, int arg1, int arg2) {
    Rect sp18;
    Rect sp20;
    Rect sp28;

    func_800A3820(&sp20, 0, 8);
    sp20.x = ent->unk60;
    sp20.w = ent->unk64;
    sp18 = sp20;
    func_800A3820(&sp28, 0, 8);
    sp28.x = ent->unk24 + ent->unk60 / 4;
    sp28.y = ent->unk28 - 0xA0;
    sp28.w = ent->unk2C + ent->unk64 / 4;
    sp20 = sp28;
    if (ent->unkA0 > 0) {
        sp20.y += ent->unkA0;
    }
    Effect_SpawnRings_800702E4(&sp20, D_80143850_hitRing, 1, 0, &sp18);
    TVTower_SpawnSmoke8_8013DE24(&sp20);
    TVTower_SpawnSmoke8_8013DE24(&sp20);
    Sound_PlaySE_800878D0(0x27);
    Sound_PlaySE_800878D0(0x28);
}
