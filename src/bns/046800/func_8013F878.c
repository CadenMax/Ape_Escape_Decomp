#include "ctx.h"

typedef struct Entity {
    char unk00[0x24];
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
    char unk2E[0x32];
    s16 unk60;
    s16 unk62;
    s16 unk64;
} Entity;

extern void Obj_PlaySE_80055424(Entity *, s32);
extern void func_80059324(SVECTOR *, Entity *, s32, SVECTOR *);

void func_8013F878(Entity *arg0, s32 arg1) {
    SVECTOR sp10;
    SVECTOR sp18;

    if (arg1 == 0) {
        sp18.vx = arg0->unk60 / 32;
        sp18.vy = arg0->unk62 / 32;
        sp18.vz = arg0->unk64 / 32;
        sp10.vx = arg0->unk24 + ((arg0->unk60 * 45) >> 9);
        sp10.vy = arg0->unk28 - 0xBE;
        sp10.vz = arg0->unk2C + ((arg0->unk64 * 45) >> 9);
        Obj_PlaySE_80055424(arg0, 0x58);
        func_80059324(&sp10, arg0, 1, &sp18);
    } else if (arg1 == 2) {
        Obj_PlaySE_80055424(arg0, 0x58);
    }
}
