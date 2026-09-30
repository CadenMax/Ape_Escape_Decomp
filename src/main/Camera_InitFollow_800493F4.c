#include "ctx.h"
#include "player.h"

typedef struct {
    u8 pad0[0xA];
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
    u8 pad20[0x30 - 0x20];
    s8 unk30;
    s8 unk31;
    s8 unk32;
    s8 unk33;
    s8 unk34;
    s8 unk35;
    s8 unk36;
    s8 unk37;
    s32 unk38;
    s32 unk3C;
    s32 unk40;
    s32 unk44;
    u8 pad48[0x50 - 0x48];
    s16 unk50;
    s16 unk52;
    s16 unk54;
    s16 unk56;
    s16 unk58;
    s16 unk5A;
    s16 unk5C;
    s16 unk5E;
    u8 pad60[0x6E - 0x60];
    s16 unk6E;
    u8 pad70[0x80 - 0x70];
    s8 unk80;
    s8 unk81;
} Struct800493F4;

extern Player D_800EC2A0_player;
extern s32 Math_AngleXZ_80046360(s32 arg0, s32 arg1);

void Camera_InitFollow_800493F4(Struct800493F4 *arg0) {
    arg0->unk40 = Math_AngleXZ_80046360(-D_800EC2A0_player.dir.vx, -D_800EC2A0_player.dir.vz);
    arg0->unk38 = 0x460;
    arg0->unk6E = 0;
    arg0->unk30 = 0;
    arg0->unk31 = 0;
    arg0->unk32 = 0;
    arg0->unk34 = 0;
    arg0->unk37 = 0;
    arg0->unk36 = 0;
    arg0->unk35 = 0;
    arg0->unk80 = 0;
    arg0->unk81 = 1;
    arg0->unk44 = arg0->unk40;
    arg0->unk1A = D_800EC2A0_player.posX;
    arg0->unk1C = D_800EC2A0_player.posY;
    arg0->unk1E = D_800EC2A0_player.posZ;
    arg0->unk50 = 0;
    arg0->unk52 = 0;
    arg0->unk54 = 0;
    arg0->unk58 = 0;
    arg0->unk5A = 0;
    arg0->unk5C = 0;
    arg0->unkA = D_800EC2A0_player.posX - (D_800EC2A0_player.dir.vx >> 1);
    arg0->unkC = D_800EC2A0_player.posY - 0x172;
    arg0->unkE = D_800EC2A0_player.posZ - (D_800EC2A0_player.dir.vz >> 1);
    arg0->unk12 = D_800EC2A0_player.posX + (D_800EC2A0_player.dir.vx >> 2);
    arg0->unk14 = D_800EC2A0_player.posY - 0x6E;
    arg0->unk16 = D_800EC2A0_player.posZ + (D_800EC2A0_player.dir.vz >> 2);
    arg0->unk33 = 1;
}
