#include "ctx.h"

typedef struct Entity {
    char unk00[0x24];
    u16 unk24;
    char unk26[0x2C - 0x26];
    u16 unk2C;
    char unk2E[0x60 - 0x2E];
    s16 unk60;
    char unk62[2];
    s16 unk64;
} Entity;

typedef struct Pos3 {
    s16 x;
    s16 z;
    s16 y;
} Pos3;

extern void Effect_Spawn_80069918(int, Pos3 *);
extern void Obj_PlaySE_80055424(Entity *, int);

void func_8013DF04(Entity *arg0) {
    Pos3 sp10;

    sp10.x = arg0->unk24 + ((s32) (arg0->unk60 * 0x19) >> 9);
    sp10.z = -0x8E4;
    sp10.y = arg0->unk2C + ((s32) (arg0->unk64 * 0x19) >> 9);
    Effect_Spawn_80069918(0x100, &sp10);
    Obj_PlaySE_80055424(arg0, 0xA3);
}
