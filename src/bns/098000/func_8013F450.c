#include "ctx.h"

typedef struct Unk8013F450 {
    u8 unk00[0x24];
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
} Unk8013F450;

extern void Effect_Spawn_80069918(s32, SVECTOR *);

void func_8013F450(Unk8013F450 *arg0) {
    SVECTOR sp10;

    sp10.vx = arg0->unk24;
    sp10.vy = arg0->unk28;
    sp10.vz = arg0->unk2C;
    Effect_Spawn_80069918(5, &sp10);
}
