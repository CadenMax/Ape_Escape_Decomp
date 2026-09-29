#include "ctx.h"

typedef struct UnkA {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u16 unk6;
} UnkA;

typedef struct UnkB {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
} UnkB;

typedef struct Vec3 {
    s32 x;
    s32 y;
    s32 z;
} Vec3;

typedef struct MainStruct {
    /* 0x00 */ UnkA *unk0;
    /* 0x04 */ s32 unk04;
    /* 0x08 */ s32 unk08;
    /* 0x0C */ s32 unk0C;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ UnkB *unk14;
    /* 0x18 */ s32 unk18[18];
    /* 0x60 */ s32 unk60[2];
    /* 0x68 */ s32 unk68[38];
    /* 0x100 */ s16 unk100;
} MainStruct;

extern MainStruct D_800EC2A0_player;
extern s32 D_800E7DC0;
extern s32 *D_800EC418;

extern void func_80014D90(MainStruct *);
extern void func_80014AA4(s32 *, s32 *, UnkB *, s32);
extern void func_800305D0(UnkB *, Vec3 *);
extern void func_80015524(MainStruct *, s32);
extern void Model_ProjectVerts_80016A80(MainStruct *);
extern void func_8001D4C8(s32 *, u16);
extern void func_8001D550(s32 *, s32 *, MainStruct *);

void func_80068A50(void) {
    Vec3 sp10;
    s16 temp;
    s32 t;

    temp = D_800EC2A0_player.unk100;
    if (temp < 8) {
        func_80014D90(&D_800EC2A0_player);
        func_80014AA4(D_800EC2A0_player.unk60, D_800EC2A0_player.unk68, D_800EC2A0_player.unk14, 0);
        t = 0x1000 - (temp << 9);
        sp10.x = t;
        sp10.y = (temp << 11) + 0x1000;
        sp10.z = t;
        func_800305D0(D_800EC2A0_player.unk14, &sp10);
        D_800EC2A0_player.unk14->unk14 = 0;
        D_800EC2A0_player.unk14->unk18 = temp << 5;
        D_800EC2A0_player.unk14->unk1C = 0;
        func_80015524(&D_800EC2A0_player, 7);
        Model_ProjectVerts_80016A80(&D_800EC2A0_player);
        func_8001D4C8(&D_800E7DC0, D_800EC2A0_player.unk0->unk6);
        func_8001D550(D_800EC418, &D_800E7DC0, &D_800EC2A0_player);
    }
}
