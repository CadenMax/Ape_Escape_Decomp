#include "ctx.h"

typedef struct Entity {
    char pad0[0x24];
    s32 unk24;
    char pad28[0x2C - 0x28];
    s32 unk2C;
    char pad30[0x60 - 0x30];
    s16 unk60;
    char pad62[0x64 - 0x62];
    s16 unk64;
    char pad66[0x94 - 0x66];
    s16 unk94;
    s16 unk96;
    s16 unk98;
    char pad9A[0xAC - 0x9A];
    s16 unkAC;
    char padAE[0xE0 - 0xAE];
    u32 unkE0;
} Entity;

extern s16 func_800527AC(void);
extern s32 func_800526A8(Entity *, s16);
extern s16 func_8002FC40(s16);
extern s16 func_8002FB70(s16);

s32 func_800572EC(Entity *e) {
    s32 ret;
    s16 angle;

    e->unk96 += 7;
    ret = func_800526A8(e, func_800527AC());
    if ((e->unkE0 >> 5) & 1) {
        e->unk24 += e->unk94;
        e->unk2C += e->unk98;
        angle = (e->unkAC + 0x800) % 0x1000;
        e->unkAC = angle;
        e->unk60 = func_8002FC40(angle);
        e->unk64 = func_8002FB70(e->unkAC);
        ret = 0;
        e->unkE0 &= ~0x20;
    }
    return ret;
}
