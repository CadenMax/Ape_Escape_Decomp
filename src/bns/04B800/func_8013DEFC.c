#include "ctx.h"

typedef struct Vec3s16 {
    s16 x;
    s16 y;
    s16 z;
} Vec3s16;

typedef struct Entity8013DEFC {
    char pad0[0x24];
    u16 unk24;
    char pad26[0x2C - 0x26];
    u16 unk2C;
    char pad2E[0x74 - 0x2E];
    Vec3s16 *unk74;
    char pad78[0xE0 - 0x78];
    u32 unkE0;
} Entity8013DEFC;

extern void func_8006AC50(Vec3s16 *pos, s32 arg1, s32 arg2);

void func_8013DEFC(Entity8013DEFC *arg0, s32 arg1) {
    Vec3s16 sp10;
    u32 flags;
    Vec3s16 *pos;

    flags = arg0->unkE0;
    pos = arg0->unk74;
    if ((flags >> 2) & 1) {
        arg0->unkE0 = flags & ~0x2000;
        pos->x = arg0->unk24;
        pos->z = arg0->unk2C;
    } else {
        arg0->unkE0 = flags | 0x2000;
    }
    sp10.x = pos->x;
    sp10.y = pos->y + 0xDC;
    sp10.z = pos->z;
    func_8006AC50(&sp10, 2, arg1 != 0);
}
