#include "ctx.h"

typedef struct Vec8 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Vec8;

typedef struct Vec2s {
    s16 x;
    s16 z;
    s16 unk4;
    s16 unk6;
} Vec2s;

typedef struct Vec3l {
    s32 x;
    s32 z;
    s32 d;
    s32 unkC;
} Vec3l;

typedef struct Unk8005815CSub {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    Vec8 unk18;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    s16 unk26;
} Unk8005815CSub;

typedef struct Model {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    s32 unk18;
    void *unk1C;
} Model;

typedef struct Camera {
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
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    s32 unk34;
    s32 unk38;
    s32 unk3C;
    s32 unk40;
    s16 unk44;
    s16 unk46;
} Camera;

typedef struct Struct932A8 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
} Struct932A8;

extern Model *D_800B4E24;
extern Camera D_800EC2A0_player;
extern s32 D_800EC2C4;

extern void func_8002FCE0(Vec8 *, void *);
extern void func_80030200(Vec8 *, Vec8 *);
extern u32 func_800934D8(Vec2s *, Vec2s *, s16, Vec3l *);
extern Unk8005815CSub *func_80072280(void);
extern void Collision_Set_80071EA4(s32, void *, void *);

s32 func_80140B84(Struct932A8 *arg0) {
    Vec8 sp10;
    Vec3l sp18;
    Vec2s sp28;
    Vec2s sp30;
    Unk8005815CSub *p;
    s16 ang;
    s16 i;

    if (arg0->unkC < 0) {
        return 0;
    }

    ang = arg0->unk6 + arg0->unkA;
    arg0->unk6 = ang;
    if (ang > 0x1000) {
        arg0->unk6 = ang - 0x1000;
    } else if (ang < 0) {
        arg0->unk6 = ang + 0x1000;
    }

    sp10.unk4 = 0;
    sp10.unk2 = 0;
    sp10.unk0 = arg0->unk6;
    func_8002FCE0(&sp10, D_800B4E24[arg0->unkC].unk1C);

    if (arg0->unk12 < (D_800B4E24[arg0->unkC].unk10 - D_800EC2C4 >= 0 ?
        D_800B4E24[arg0->unkC].unk10 - D_800EC2C4 :
        D_800EC2C4 - D_800B4E24[arg0->unkC].unk10)) return 0;

    sp28.x = D_800B4E24[arg0->unkC].unk14;
    sp28.z = D_800B4E24[arg0->unkC].unk12;
    sp30.x = D_800EC2A0_player.unk2C;
    sp30.z = D_800EC2A0_player.unk28 - D_800EC2A0_player.unk46 / 2;
    for (i = 0; i < 2; i++) {
        ang = arg0->unk6 + (i * 0x400);
        if (ang > 0x1000) ang -= 0x1000;
        if (func_800934D8(&sp28, &sp30, -ang, &sp18) > arg0->unk10) continue;
        if (sp18.d >= arg0->unkE) continue;
        sp10.unk0 = D_800EC2A0_player.unk24 - D_800B4E24[arg0->unkC].unk10;
        sp10.unk2 = D_800EC2A0_player.unk28 - sp18.z;
        sp10.unk4 = D_800EC2A0_player.unk2C - sp18.x;
        func_80030200(&sp10, &sp10);
        if (D_800B4E24[arg0->unkC].unk10 < D_800EC2A0_player.unk24) i = -1;
        else i = 1;
        p = func_80072280();
        if (p != 0) {
            p->unk18 = sp10;
            p->unk0 = D_800EC2A0_player.unk24 + (i << 6);
            p->unk4 = D_800EC2A0_player.unk28;
            p->unk8 = D_800EC2A0_player.unk2C;
            p->unk20 = arg0->unkE;
            p->unk24 = 1;
            p->unk26 = 0x203;
            Collision_Set_80071EA4(6, p, 0);
        }
        break;
    }
    return 0;
}
