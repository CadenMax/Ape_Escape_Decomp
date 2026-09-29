#include "ctx.h"

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

typedef struct {
    u8 pad0[0x24];
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
    u8 pad2E[0xC8 - 0x2E];
    u8 unkC8;
} Entity;

extern void Effect_Spawn_80069918(int, Vec3s *);

void func_8013E7D8(Entity *arg0) {
    Vec3s sp10;

    if (arg0->unkC8 != 0) {
        sp10.x = arg0->unk24;
        sp10.y = arg0->unk28 - 0xAA;
        sp10.z = arg0->unk2C;
        Effect_Spawn_80069918(0x10B, &sp10);
    }
}
