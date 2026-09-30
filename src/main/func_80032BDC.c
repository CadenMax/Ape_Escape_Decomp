#include "ctx.h"
#include "player.h"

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

extern Player D_800EC2A0_player;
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
    D_800EC2A0_player.rootTrans[0] = D_800EC2A0_player.posX = sp10.unk0;
    D_800EC2A0_player.rootTrans[2] = D_800EC2A0_player.posZ = sp10.unk8;
    temp = func_80043420(sp10.unk0, sp10.unk4, sp10.unk8);
    D_800EC2A0_player.rootTrans[1] = temp;
    D_800EC2A0_player.groundY = temp;
    D_800EC2A0_player.posY = temp;
    D_800EC2A0_player.unk44 = 0x40;
    D_800EC2A0_player.unk48 = 1;
    D_800EC2A0_player.animFrame = 0;
    D_800EC2A0_player.state = 0;
    D_800EC2A0_player.unk8C = 0;
    D_800EC2A0_player.stateFlags = 0;
    D_800EC2A0_player.moveX = 0;
    D_800EC2A0_player.moveY = 0;
    D_800EC2A0_player.moveZ = 0;
    D_800EC2A0_player.velX = 0;
    D_800EC2A0_player.velZ = 0;
    D_800EC2A0_player.unk108 = 0;
    D_800EC2A0_player.unk110 = 0;
    D_800EC2A0_player.collFlags = 0x200;
    D_800EC2A0_player.unk58 = -1;
    D_800EC2A0_player.unk102 = 0;
    D_800EC2A0_player.animData = D_800EC410.unk81A8;
    sp38.x = sp10.unk18;
    sp38.y = sp10.unk1C;
    sp38.z = sp10.unk20;
    func_80030200(&sp38, &sp38);
    D_800EC2A0_player.unk68.vy = 0x1000;
    D_800EC2A0_player.unk68.vx = 0;
    D_800EC2A0_player.unk68.vz = 0;
    D_800EC2A0_player.boneMats = D_800E9D20;
    D_800EC2A0_player.dir.vx = sp38.x;
    D_800EC2A0_player.dir.vy = sp38.y;
    D_800EC2A0_player.dir.vz = sp38.z;
    Collision_Set_80071EA4(1, &D_800EC2A0_player.posX, &D_800EC2A0_player);
    func_80047774();
    return 0;
}
