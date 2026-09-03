#include "ctx.h"

typedef struct Entity {
    u8 pad0[0x24];
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
    u8 pad2E[0xAC - 0x2E];
    s16 unkAC;
} Entity;

typedef struct Pos3 {
    s16 x;
    s16 y;
    s16 z;
} Pos3;

extern u16 D_800AE9D0;

#define D_800AE9D2 (*(u16 *) ((u8 *) &D_800AE9D0 + 2))

extern s32 func_8002FC40(s32 angle);
extern s32 func_8002FB70(s32 angle);
extern void func_8006D5A8(Pos3 *pos);

void func_8013F240(Entity *arg0, s32 arg1) {
    Pos3 sp10;
    s32 ang;

    if (arg1 != 0) {
        D_800AE9D0 = D_800AE9D0 * 5 + 1;
        ang = (arg0->unkAC + (s32) ((D_800AE9D0 >> 8) << 12) / 1020 + 0x600) % 4096;
    } else {
        D_800AE9D0 = D_800AE9D0 * 5 + 1;
        ang = (arg0->unkAC + (s32) ((D_800AE9D0 >> 8) << 12) / 510 + 0xC00) % 4096;
    }
    sp10.x = arg0->unk24 + ((func_8002FC40(ang) << 8) >> 12);
    D_800AE9D2 = D_800AE9D2 * 5 + 1;
    sp10.y = arg0->unk28 - (D_800AE9D2 >> 9) - 0x12C;
    sp10.z = arg0->unk2C + ((func_8002FB70(ang) << 8) >> 12);
    func_8006D5A8(&sp10);
}
