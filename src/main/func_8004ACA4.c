#include "ctx.h"

typedef struct Actor {
    u8 pad0[0xC];
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    u8 pad18[0x38 - 0x18];
    s32 unk38;
    u8 pad3C[0xB0 - 0x3C];
} Actor;

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u16 unk8;
    u16 unkA;
    u16 unkC;
    u16 unkE;
    u16 unk10;
    u8 pad12[8];
    u16 unk1A;
} Scratch;

typedef struct {
    u8 pad0[0x6];
    u16 unk6;
    u8 pad8[0x18 - 0x8];
    u8 unk18;
    u8 pad19[0x32 - 0x19];
    u8 unk32;
    u8 unk33;
    u8 pad34[0x46 - 0x34];
    u8 unk46;
} Struct800E6990;

typedef struct {
    u8 pad0[0xA2];
    s8 unkA2;
    s8 unkA3;
    u8 padA4[0x158 - 0xA4];
    s32 unk158;
} Struct800E53E0;

typedef struct {
    u8 pad0[0x24];
    s16 unk24;
    s16 unk26;
    s16 unk28;
    s16 unk2A;
    s16 unk2C;
    u8 pad2E[0x60 - 0x2E];
    SVECTOR unk60;
    u8 pad68[0x70 - 0x68];
    s32 unk70;
} Struct800EC2A0;

typedef struct {
    u8 pad0[0x8158];
    u16 unk8158;
} Struct800EC410;

extern Struct800E6990 D_800E6990_cameraCtl;
extern Struct800E53E0 D_800E53E0;
extern Struct800EC2A0 D_800EC2A0_player;
extern Struct800EC410 D_800EC410;
extern Actor *D_800B4E00_cameras;

extern void Matrix_Identity_8004639C(MATRIX *);
extern void func_80048D30(Actor *, u16 *, s32);
extern void func_8004B5B0(s32, Actor *);
extern void func_80047578(Actor *, s32, s32, s32);
extern void func_80047484(Actor *, s32, s32, s32);
extern void func_800308B0(s32, MATRIX *);
extern void func_800300D0(MATRIX *, SVECTOR *, SVECTOR *);
extern void func_80030200(SVECTOR *, SVECTOR *);
extern void func_8004AF98(Actor *);

void func_8004ACA4(Actor *actor) {
    MATRIX sp10;
    Scratch *sp = (Scratch *)0x1F800000;
    s32 var_s6;
    s32 angle;
    s32 rot;
    s32 pitch;
    s16 limit;
    s16 temp;

    if (D_800E6990_cameraCtl.unk46 == 1) {
        D_800E6990_cameraCtl.unk32 = 0;
    }
    if (D_800E6990_cameraCtl.unk6 != 2) {
        func_80048D30(actor, &sp->unk10, actor->unk38);
        actor->unk14 = sp->unk1A - 0x12C;
        actor->unkC = sp->unk1A - 0x12C;
        actor->unk38 = (actor->unk38 + 0xE00) / 8;
        return;
    }

    var_s6 = 0;
    if ((D_800EC2A0_player.unk70 & 0xF0) == 0x80) {
        var_s6 = 0x50;
    }

    angle = D_800E53E0.unkA2 / 4;
    if (D_800E53E0.unk158 & 0x8000) {
        angle -= 0x18;
    }
    rot = angle;
    if (D_800E53E0.unk158 & 0x2000) {
        rot += 0x18;
    }

    Matrix_Identity_8004639C(&sp10);
    func_800308B0(rot, &sp10);
    func_800300D0(&sp10, &D_800EC2A0_player.unk60, &D_800EC2A0_player.unk60);
    func_80030200(&D_800EC2A0_player.unk60, &D_800EC2A0_player.unk60);

    temp = D_800EC2A0_player.unk24 + D_800EC2A0_player.unk60.vx / 2;
    actor->unk12 = temp;
    sp->unk8 = temp;

    temp = D_800EC2A0_player.unk2C + D_800EC2A0_player.unk60.vz / 2;
    actor->unk16 = temp;
    sp->unkC = temp;

    pitch = actor->unk14 + D_800E53E0.unkA3 * 2;
    if (D_800E53E0.unk158 & 0x1000) {
        pitch += 0x100;
    }
    if (D_800E53E0.unk158 & 0x4000) {
        pitch -= 0x100;
    }
    sp->unkA = pitch;

    limit = actor->unkC + 0x400;
    if (D_800E6990_cameraCtl.unk46 != 1) {
        limit = actor->unkC + 0x734;
    }
    if (limit < (s16)sp->unkA) {
        sp->unkA = limit;
    }
    if ((s16)sp->unkA < actor->unkC - 0xABC) {
        sp->unkA = actor->unkC - 0xABC;
    }

    sp->unk0 = D_800EC2A0_player.unk24;
    sp->unk2 = D_800EC2A0_player.unk28 + (var_s6 - 0xC8);
    sp->unk4 = D_800EC2A0_player.unk2C;
    func_80047578(actor, 4, 3, 4);
    func_80047484(actor, 4, 3, 4);

    D_800E6990_cameraCtl.unk33 = 0;
    func_80048D30(&D_800B4E00_cameras[D_800E6990_cameraCtl.unk18], &sp->unk10, 0x333);

    if (D_800EC410.unk8158 == 1) {
        func_8004B5B0(2, actor);
        return;
    }
    if (D_800E6990_cameraCtl.unk46 == 1) {
        func_8004AF98(actor);
    }
}
