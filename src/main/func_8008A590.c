#include "ctx.h"

typedef struct Thing {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    u16 unk12;
    s16 unk14;
    s16 unk16;
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    s16 unk26;
    s16 unk28;
    s16 unk2A;
    s16 unk2C;
    s16 unk2E;
} Thing;

typedef struct {
    u8 pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    s32 unk34;
    s32 unk38;
    u8 pad3C[0x46 - 0x3C];
    s16 unk46;
    u8 pad48[0x70 - 0x48];
    s32 unk70;
} Player;

typedef struct {
    u8 pad[0x812E];
    u16 unk812E;
} Unk800EC410;

extern Player D_800EC2A0_player;
extern Player D_800F5AE0_rcCar;
extern Unk800EC410 D_800EC410;
extern void func_8013FC18(s16, s16);
extern void func_800476B0(s16, s16, s16);
extern s32 func_80043420(s32, s32, s32);
extern void Player_SetState_80064268(s32);

s32 func_8008A590(Thing *a) {
    Player *p;
    Player *q;
    s16 dx, dy, dz;
    s16 kind;
    s16 off;

    dz = 0;
    dy = 0;
    dx = 0;
    kind = a->unk12 & 0xF00;
    if (a->unk2A != 0) {
        dx = a->unk2A * a->unk1C;
    }
    if (a->unk2C != 0) {
        dy = a->unk2C * a->unk1C;
    }
    if (a->unk2E != 0) {
        dz = a->unk2E * a->unk1C;
    }
    off = 0;
    if (kind == 0x300 && (D_800EC2A0_player.unk70 & 0xF0) == 0x60) {
        off = D_800EC2A0_player.unk46;
    }
    p = &D_800EC2A0_player;
    if (p->unk24 < a->unk0 - a->unk6 || a->unk0 + a->unk6 < p->unk24 ||
        p->unk2C < a->unk4 - a->unkA || a->unk4 + a->unkA < p->unk2C ||
        p->unk28 + off < a->unk2 - a->unk8 || a->unk2 < p->unk28 + off) {
        goto next;
    }
    switch (kind) {
    case 0x800:
        func_8013FC18(dx, dz);
        break;
    case 0x300:
        if (D_800EC410.unk812E == 0x1D) {
            func_8013FC18(dx, dz);
        }
        if ((p->unk70 & 0xF0) == 0x80) {
            p->unk30 += dx / 2;
            p->unk34 += dy / 2;
            p->unk38 += dz / 2;
        } else {
            p->unk30 += dx;
            p->unk34 += dy;
            p->unk38 += dz;
        }
        func_800476B0(dx, 0, dz);
        p = &D_800EC2A0_player;
        if ((p->unk70 & 0xF0) == 0x60) {
            if (func_80043420(p->unk24 + p->unk30, p->unk28 + p->unk34, p->unk2C + p->unk38) > p->unk28 + p->unk34) {
                Player_SetState_80064268(8);
            }
        }
        break;
    case 0x100:
        if ((p->unk70 & 0xF0) != 0xC0) {
            break;
        }
    default:
        D_800EC2A0_player.unk24 += dx;
        D_800EC2A0_player.unk28 += dy;
        D_800EC2A0_player.unk2C += dz;
        func_800476B0(dx, dy, dz);
        break;
    }
next:
    q = &D_800F5AE0_rcCar;
    if (q->unk70 == 0) {
        return 0;
    }
    if (q->unk24 < a->unk0 - a->unk6 || a->unk0 + a->unk6 < q->unk24 ||
        q->unk2C < a->unk4 - a->unkA || a->unk4 + a->unkA < q->unk2C ||
        q->unk28 < a->unk2 - a->unk8 || a->unk2 < q->unk28) {
        return 0;
    }
    if (kind != 0x300 && kind != 0x800) {
        q->unk24 += dx;
        q->unk28 += dy;
        q->unk2C += dz;
    }
    return 0;
}
