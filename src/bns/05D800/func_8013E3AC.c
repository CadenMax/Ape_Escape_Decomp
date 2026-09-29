#include "ctx.h"

typedef struct Entity {
    u8 unk00[0x24];
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
    u8 unk2E[0x60 - 0x2E];
    s16 unk60;
    s16 unk62;
    s16 unk64;
} Entity;

extern void func_80059324(SVECTOR *, Entity *, s32, s32);
extern void Obj_PlaySE_80055424(Entity *, s32);
extern void Effect_Spawn_80069918(s32, SVECTOR *);

void func_8013E3AC(Entity *arg0) {
    SVECTOR sp10;

    sp10.vx = arg0->unk24 + ((arg0->unk60 * 65) >> 10);
    sp10.vy = arg0->unk28 + 0x64;
    sp10.vz = arg0->unk2C + ((arg0->unk64 * 65) >> 10);
    func_80059324(&sp10, arg0, 0xA, 1);
    Obj_PlaySE_80055424(arg0, 0x64);
    Effect_Spawn_80069918(7, &sp10);
}
