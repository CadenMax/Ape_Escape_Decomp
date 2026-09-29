#include "ctx.h"

typedef struct UnkArgSub UnkArgSub;

typedef struct UnkArg80039E70 {
    UnkArgSub *unk0;
    s8 unk4[0xC];
} UnkArg80039E70;

typedef struct UnkEC410Entry {
    s8 unk0[16504];
} UnkEC410Entry;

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

typedef struct Unk6A20 {
    s8 pad0[0x10];
    s32 unk10;
    s32 unk14;
    s8 pad18[0xE0 - 0x18];
    s32 unkE0;
} Unk6A20;

typedef struct Scratch {
    s8 pad0[0x48];
    s32 unk48;
    s32 unk4C;
    s32 unk50;
} Scratch;

typedef struct Struct800B4E30 {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s8 pad10[0x24 - 0x10];
    UnkB *unk24;
    s8 pad28[0x34 - 0x28];
    s32 unk34;
    s32 unk38;
    s32 unk3C;
    s8 pad40[0x6C - 0x40];
    s16 unk6C;
    s8 pad6E[0x86 - 0x6E];
    s16 unk86;
} Struct800B4E30;

typedef struct Struct800EC2A0 {
    s8 pad0[0x18];
    s32 unk18;
    s8 pad1C[0x24 - 0x1C];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s8 pad30[0x5C - 0x30];
    s16 unk5C;
    s8 pad5E[0x60 - 0x5E];
    s32 unk60;
    s8 pad64[0x68 - 0x64];
    s32 unk68;
    s8 pad6C[0x120 - 0x6C];
    s32 unk120;
    s32 unk124;
    s32 unk128;
} Struct800EC2A0;

typedef struct Struct800EC410 {
    s32 unk0;
    s8 pad4[0xC - 0x4];
    s32 unkC;
    s8 pad10[0x80 - 0x10];
    UnkEC410Entry unk80[1];
} Struct800EC410;

extern Struct800B4E30 *D_800B4E30;
extern Struct800EC2A0 D_800EC2A0_player;
extern Struct800EC410 D_800EC410;
extern u8 D_800E7DC0[];

extern void Player_CheckTransitions_80064A38(s32);
extern void Model_Draw_80017CF4(UnkEC410Entry *, s32 *, UnkArg80039E70 *);
extern void func_80014AA4(s32 *, s32 *, UnkB *, s32);
extern void Model_ProjectVerts_80016A80(Unk6A20 *);
extern void func_8002022C(s32 *, s32 *, s32, s32);
extern void Model_PoseBones_800157A0(Unk6A20 *, s32);

void func_80068838(void) {
    Scratch *scr;
    s32 arg;
    u32 temp;

    scr = (Scratch *)0x1F800000;
    scr->unk48 = D_800B4E30->unk4;
    arg = D_800B4E30->unk8;
    scr->unk4C = arg;
    scr->unk50 = D_800B4E30->unkC;
    D_800EC2A0_player.unk18 = D_800B4E30->unk0;
    D_800EC2A0_player.unk5C++;
    D_800EC2A0_player.unk120 = 0;
    D_800EC2A0_player.unk124 = 0;
    D_800EC2A0_player.unk128 = 0;
    Player_CheckTransitions_80064A38(arg);
    D_800B4E30->unk34 = D_800EC2A0_player.unk24;
    D_800B4E30->unk38 = D_800EC2A0_player.unk28;
    D_800B4E30->unk3C = D_800EC2A0_player.unk2C;
    D_800B4E30->unk6C = D_800EC2A0_player.unk5C;
    func_80014AA4(&D_800EC2A0_player.unk60, &D_800EC2A0_player.unk68, D_800B4E30->unk24, 1);
    Model_PoseBones_800157A0((Unk6A20 *)((u8 *)D_800B4E30 + 0x10), 1);
    Model_ProjectVerts_80016A80((Unk6A20 *)((u8 *)D_800B4E30 + 0x10));
    Model_Draw_80017CF4(&D_800EC410.unk80[D_800EC410.unkC], (s32 *)D_800E7DC0,
                  (UnkArg80039E70 *)((u8 *)D_800B4E30 + 0x10));
    if (D_800B4E30->unk86 == 5) {
        temp = D_800EC410.unk0 & 0x1F;
        if (temp >= 0x11U) {
            temp = 0x20 - temp;
        }
        func_8002022C((s32 *)&D_800E7DC0[0x268], (s32 *)&D_800E7DC0[0x270], temp + 0x18, 0xFF8080);
    }
    scr->unk48 = D_800B4E30->unk4;
    scr->unk4C = D_800B4E30->unk8;
    scr->unk50 = D_800B4E30->unkC;
}
