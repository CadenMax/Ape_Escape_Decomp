#include "ctx.h"

typedef struct Entity {
    char unk00[0x24];
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
    char unk2E[0xAC - 0x2E];
    s16 unkAC;
} Entity;

extern u16 D_800AE9D0;
extern u16 D_800AE9D2;

extern s32 func_8002FC40(s32 angle);
extern s32 func_8002FB70(s32 angle);
extern void func_8006D5A8(SVECTOR *pos);

void func_8013F084(Entity *arg0) {
    SVECTOR sp10;
    s32 angle;
    s32 t;
    u16 r;

    r = D_800AE9D0 * 5 + 1;
    D_800AE9D0 = r;
    t = arg0->unkAC + (((r >> 8) << 12) / 510);
    angle = (t + 0xC00) % 0x1000;

    sp10.vx = arg0->unk24 + ((func_8002FC40(angle) * 0x100) >> 12);
    D_800AE9D2 = D_800AE9D2 * 5 + 1;
    sp10.vy = arg0->unk28 - (D_800AE9D2 >> 9) - 0xC8;
    sp10.vz = arg0->unk2C + ((func_8002FB70(angle) * 0x100) >> 12);
    func_8006D5A8(&sp10);
}
