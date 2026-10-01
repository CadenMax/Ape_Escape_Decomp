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

void Camera_InitFollow_800493F4(Struct800493F4 *cam) {
    cam->unk40 = Math_AngleXZ_80046360(-D_800EC2A0_player.dir.vx, -D_800EC2A0_player.dir.vz);
    cam->unk38 = 0x460;
    cam->unk6E = 0;
    cam->unk30 = 0;
    cam->unk31 = 0;
    cam->unk32 = 0;
    cam->unk34 = 0;
    cam->unk37 = 0;
    cam->unk36 = 0;
    cam->unk35 = 0;
    cam->unk80 = 0;
    cam->unk81 = 1;
    cam->unk44 = cam->unk40;
    cam->unk1A = D_800EC2A0_player.posX;
    cam->unk1C = D_800EC2A0_player.posY;
    cam->unk1E = D_800EC2A0_player.posZ;
    cam->unk50 = 0;
    cam->unk52 = 0;
    cam->unk54 = 0;
    cam->unk58 = 0;
    cam->unk5A = 0;
    cam->unk5C = 0;
    cam->unkA = D_800EC2A0_player.posX - (D_800EC2A0_player.dir.vx >> 1);
    cam->unkC = D_800EC2A0_player.posY - 0x172;
    cam->unkE = D_800EC2A0_player.posZ - (D_800EC2A0_player.dir.vz >> 1);
    cam->unk12 = D_800EC2A0_player.posX + (D_800EC2A0_player.dir.vx >> 2);
    cam->unk14 = D_800EC2A0_player.posY - 0x6E;
    cam->unk16 = D_800EC2A0_player.posZ + (D_800EC2A0_player.dir.vz >> 2);
    cam->unk33 = 1;
}
