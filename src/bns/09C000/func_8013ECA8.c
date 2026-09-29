#include "ctx.h"

typedef struct Entity8013ECA8 {
    u8 unk00[0x24];
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
} Entity8013ECA8;

extern void Effect_Spawn_80069918(s32, SVECTOR *);

void func_8013ECA8(Entity8013ECA8 *arg0, s32 arg1) {
    SVECTOR sp10;

    sp10.vx = arg0->unk24;
    sp10.vy = (arg0->unk28 - arg1 * 11) - 0xC8;
    sp10.vz = arg0->unk2C;
    Effect_Spawn_80069918(0x2D, &sp10);
}
