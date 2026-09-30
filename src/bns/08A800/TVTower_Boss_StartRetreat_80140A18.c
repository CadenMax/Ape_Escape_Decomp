#include "ctx.h"

typedef struct Vec4s {
    s16 x;
    s16 y;
    s16 z;
    s16 w;
} Vec4s;

typedef struct Entity {
    u8 unk00[0x71];
    u8 unk71;
    u8 unk72;
    u8 unk73;
    u8 unk74[0x88 - 0x74];
    Vec4s unk88;
    Vec4s unk90;
    u8 unk98[0xB0 - 0x98];
    s16 unkB0;
} Entity;

extern void TVTower_SetActorAnim_80140948(Entity *arg0, s32 arg1);
extern void Sound_PlaySE_800878D0(s32 arg0);

void TVTower_Boss_StartRetreat_80140A18(Entity *arg0) {
    arg0->unk71 = 0xF;
    arg0->unk88.y = -0x1800;
    arg0->unk88.z = 0x1400;
    arg0->unk88.x = 0;
    arg0->unk90 = arg0->unk88;
    arg0->unk73 = 1;
    arg0->unkB0 = 0;
    TVTower_SetActorAnim_80140948(arg0, 9);
    Sound_PlaySE_800878D0(0x8C);
    Sound_PlaySE_800878D0(0x4D);
}
