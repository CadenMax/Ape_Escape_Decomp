#include "ctx.h"

typedef struct Entity {
    u8 pad0[0x28];
    u16 unk28;
    u8 pad2A[0x71 - 0x2A];
    s8 unk71;
    u8 pad72[0x7C - 0x72];
    s32 unk7C;
    s32 unk80;
    s32 unk84;
    SVECTOR unk88;
    SVECTOR unk90;
    u8 pad98[0xB2 - 0x98];
    s16 unkB2;
    s16 unkB4;
    s16 unkB6;
    u8 padB8[0xBC - 0xB8];
    s32 unkBC;
} Entity;

extern void TVTower_SetActorAnim_80140948(Entity *, s32);
extern void Sound_PlaySE_800878D0(s32);
extern void TVTower_LoopSEBStart_8013DC10(s32);
extern u8 D_80143F05;

void TVTower_Boss_StartTakeoff_8014097C(Entity *self) {
    self->unk71 = 8;
    self->unk88.vy = -0x1480;
    self->unk88.vz = 0x978;
    self->unk88.vx = 0;
    self->unk90 = self->unk88;
    self->unk7C = 0x400;
    self->unk84 = 0x578;
    self->unkB2 = 0x28;
    self->unkBC = 0;
    self->unkB6 = -0x3C;
    self->unk90.vy = self->unk28;
    TVTower_SetActorAnim_80140948(self, 5);
    Sound_PlaySE_800878D0(0x8C);
    TVTower_LoopSEBStart_8013DC10(0xBB);
    D_80143F05 = 0;
}
