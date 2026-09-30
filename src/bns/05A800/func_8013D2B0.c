#include "ctx.h"
#include "player.h"

typedef struct Entity {
    char unk00[0x24];
    s32 unk24;
    char unk28[0x4];
    s32 unk2C;
    char unk30[0x6A];
    s16 unk9A;
    char unk9C[0x2];
    s16 unk9E;
    char unkA0[0x6];
    s16 unkA6;
    char unkA8[0x4];
    s16 unkAC;
} Entity;

extern Player D_800EC2A0_player;
extern s32 Player_WithinXZ_80057114(s32 x, s32 z, s32 y);
extern s32 Math_AngleXZ_80046360(s32 x, s32 z);

void func_8013D2B0(Entity *e) {
    if (Player_WithinXZ_80057114(e->unk9A, e->unk9E, e->unkA6 - 0x32) != 0) {
        e->unkAC = (Math_AngleXZ_80046360(D_800EC2A0_player.posX - e->unk24, D_800EC2A0_player.posZ - e->unk2C) + 0x1000) % 0x1000;
    } else {
        e->unkAC = (Math_AngleXZ_80046360(e->unk9A - e->unk24, e->unk9E - e->unk2C) + 0x1100) % 0x1000;
    }
}
