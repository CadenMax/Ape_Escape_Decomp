#include "ctx.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
} Struct80010C3C;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

typedef struct {
    u8 pad0[0x14];
    void *unk14;
    s32 unk18;
    s16 unk1C;
    s16 unk1E;
    s16 unk20;
    s16 unk22;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    s32 unk34;
    s32 unk38;
    u8 pad3C[0x8];
    s16 unk44;
    s16 unk46;
    s16 unk48;
    s16 unk4A;
    u8 pad4C[0xC];
    s16 unk58;
    s16 unk5A;
    s16 unk5C;
    s16 unk5E;
    s16 unk60;
    s16 unk62;
    s16 unk64;
    s16 unk66;
    s16 unk68;
    s16 unk6A;
    s16 unk6C;
    s16 unk6E;
    s32 unk70;
    u8 pad74[0x18];
    s16 unk8C;
    u8 pad8E[0x74];
    s16 unk102;
    u8 pad104[0x4];
    s32 unk108;
    s32 unk10C;
    s32 unk110;
    s32 unk114;
    s32 unk118;
    s32 unk11C;
    u8 pad120[0xC];
    s32 unk12C;
} StructEC2A0;

typedef struct {
    u8 pad0[0x812E];
    u16 unk812E;
    u16 unk8130;
    u16 unk8132;
    u8 pad8134[0x74];
    s32 unk81A8;
    u8 pad81AC[0xB4];
    s16 unk8260;
    s16 unk8262;
    s16 unk8264;
    s16 unk8266;
    s16 unk8268;
    s16 unk826A;
    s16 unk826C;
} StructEC410;

extern StructEC2A0 D_800EC2A0_player;
extern StructEC410 D_800EC410;
extern u8 D_800E9D20[];

extern s16 func_80043420(s32 arg0, s32 arg1, s32 arg2);
extern void Collision_Set_80071EA4(s32, void *, void *);
extern void func_80010C3C(u16 arg0, u16 arg1, Struct80010C3C *arg2);
extern void func_80030200(Vec3s *, Vec3s *);
extern void func_80047774(void);

s32 func_80032BDC(void) {
    Struct80010C3C sp10;
    Vec3s sp38;
    s16 temp;

    func_80010C3C(D_800EC410.unk812E, D_800EC410.unk8132, &sp10);
    D_800EC410.unk8260 = sp10.unkC;
    D_800EC410.unk8262 = sp10.unk10;
    D_800EC410.unk8264 = sp10.unk14;
    D_800EC410.unk8268 = sp10.unk0;
    D_800EC410.unk826A = sp10.unk4;
    D_800EC410.unk826C = sp10.unk8;
    D_800EC2A0_player.unk1C = D_800EC2A0_player.unk24 = sp10.unk0;
    D_800EC2A0_player.unk20 = D_800EC2A0_player.unk2C = sp10.unk8;
    temp = func_80043420(sp10.unk0, sp10.unk4, sp10.unk8);
    D_800EC2A0_player.unk1E = temp;
    D_800EC2A0_player.unk12C = temp;
    D_800EC2A0_player.unk28 = temp;
    D_800EC2A0_player.unk44 = 0x40;
    D_800EC2A0_player.unk48 = 1;
    D_800EC2A0_player.unk5C = 0;
    D_800EC2A0_player.unk5E = 0;
    D_800EC2A0_player.unk8C = 0;
    D_800EC2A0_player.unk70 = 0;
    D_800EC2A0_player.unk30 = 0;
    D_800EC2A0_player.unk34 = 0;
    D_800EC2A0_player.unk38 = 0;
    D_800EC2A0_player.unk114 = 0;
    D_800EC2A0_player.unk11C = 0;
    D_800EC2A0_player.unk108 = 0;
    D_800EC2A0_player.unk110 = 0;
    D_800EC2A0_player.unk4A = 0x200;
    D_800EC2A0_player.unk58 = -1;
    D_800EC2A0_player.unk102 = 0;
    D_800EC2A0_player.unk18 = D_800EC410.unk81A8;
    sp38.x = sp10.unk18;
    sp38.y = sp10.unk1C;
    sp38.z = sp10.unk20;
    func_80030200(&sp38, &sp38);
    D_800EC2A0_player.unk6A = 0x1000;
    D_800EC2A0_player.unk68 = 0;
    D_800EC2A0_player.unk6C = 0;
    D_800EC2A0_player.unk14 = D_800E9D20;
    D_800EC2A0_player.unk60 = sp38.x;
    D_800EC2A0_player.unk62 = sp38.y;
    D_800EC2A0_player.unk64 = sp38.z;
    Collision_Set_80071EA4(1, &D_800EC2A0_player.unk24, &D_800EC2A0_player);
    func_80047774();
    return 0;
}
