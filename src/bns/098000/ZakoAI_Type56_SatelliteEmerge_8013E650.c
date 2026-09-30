#include "ctx.h"

typedef struct Foo {
    u8 pad0[0x24];
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
    u8 pad2E[0x72 - 0x2E];
    s8 unk72;
    s8 unk73;
    u8 pad74[0x7D - 0x74];
    s8 unk7D;
    u8 pad7E[0x84 - 0x7E];
} Foo;

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

extern Foo D_80140A60_satellites[];

extern void ZakoAI_Type56_SatelliteSetAnim_8013D8F0(Foo *, s32);
extern void Effect_Spawn_80069918(s32, Vec3s *);
extern void ZakoAI_Type56_SatelliteAddCollision_8013E2C4(Foo *);

void ZakoAI_Type56_SatelliteEmerge_8013E650(s32 arg0, s32 arg1) {
    Foo *p;
    s32 idx;
    Vec3s sp10;

    idx = arg1 / 5;
    arg1 = 5 - (arg1 % 5);
    p = &D_80140A60_satellites[idx];
    p->unk73 = arg1;
    p->unk72 = 1;
    ZakoAI_Type56_SatelliteSetAnim_8013D8F0(p, 0);
    if (arg1 == 5) {
        sp10.x = p->unk24;
        sp10.y = p->unk28;
        sp10.z = p->unk2C;
        Effect_Spawn_80069918(5, &sp10);
        ZakoAI_Type56_SatelliteAddCollision_8013E2C4(p);
        p->unk7D = idx * 0x33;
    }
}
