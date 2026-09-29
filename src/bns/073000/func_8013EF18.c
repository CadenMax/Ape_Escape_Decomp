#include "ctx.h"

typedef struct {
    u8 pad0[0x24];
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
    u8 pad2E[0xAC - 0x2E];
    s16 unkAC;
} Entity8013EF18;

extern u16 D_800AE9D0;
extern u16 D_800AE9D2;
extern s32 func_8002FC40(s32);
extern s32 func_8002FB70(s32);
extern void Effect_Spawn_80069918(s32, SVECTOR *);

void func_8013EF18(Entity8013EF18 *arg0) {
    SVECTOR sp10;
    s32 angle;

    D_800AE9D0 = (D_800AE9D0 * 5) + 1;
    angle = (arg0->unkAC + ((((D_800AE9D0 >> 8) << 12) / 510)) + 0xC00) % 0x1000;
    sp10.vx = arg0->unk24 + ((func_8002FC40(angle) << 8) >> 12);
    D_800AE9D2 = (D_800AE9D2 * 5) + 1;
    sp10.vy = (arg0->unk28 - (D_800AE9D2 >> 8)) - 0x12C;
    sp10.vz = arg0->unk2C + ((func_8002FB70(angle) << 8) >> 12);
    Effect_Spawn_80069918(7, &sp10);
}
