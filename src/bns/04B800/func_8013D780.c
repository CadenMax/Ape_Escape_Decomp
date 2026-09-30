#include "ctx.h"
#include "player.h"

typedef struct Entity {
    char unk_00[0x24];
    s32 unk_24;
    char unk_28[0x4];
    s32 unk_2C;
    char unk_30[0x2C];
    u16 unk_5C;
    char unk_5E[0x21];
    u8 unk_7F;
    char unk_80[0x8];
    u16 *unk_88;
} Entity;

extern Player D_800EC2A0_player;

extern s32 func_80056E9C(s32, s32, s32);
extern void func_800553EC(Entity *, s32);
extern void Obj_PlaySE_80055424(Entity *, s32);

void func_8013D780(Entity *arg0) {
    s32 temp_s1;

    temp_s1 = arg0->unk_5C - arg0->unk_88[arg0->unk_7F * 2];
    if ((func_80056E9C(arg0->unk_24 - D_800EC2A0_player.posX, arg0->unk_2C - D_800EC2A0_player.posZ, 0xFA0) != 0) && ((temp_s1 == 0xF) || (temp_s1 == 0x31))) {
        func_800553EC(arg0, 1);
        Obj_PlaySE_80055424(arg0, 0xAC);
    }
}
