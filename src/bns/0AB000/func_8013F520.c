#include "ctx.h"

typedef struct {
    u8 pad0[0x24];
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
    u16 unk2E;
    s32 unk30;
    s32 unk34;
    s32 unk38;
} UnkEC2A0;

typedef struct {
    u8 pad0[0x1A];
    s16 unk1A;
    u16 unk1C;
    s16 unk1E;
    s16 unk20;
    u8 pad22[0xA];
    SVECTOR unk2C;
} Unk1408C0;

extern UnkEC2A0 D_800EC2A0_player;
extern SVECTOR D_801408EC;
extern u16 D_800AE9D0;

extern void func_8013E500(SVECTOR *, SVECTOR *, s32, s32, s32);

void func_8013F520(void) {
    SVECTOR sp18;
    Unk1408C0 *p;
    s32 c;
    s32 t;
    s16 n;
    u16 u;
    s16 a;
    s16 b;
    s16 cc;

    a = D_800EC2A0_player.unk24;
    b = D_800EC2A0_player.unk28;
    cc = D_800EC2A0_player.unk2C;
    D_801408EC.vx = a;
    D_801408EC.vy = b - 0x80;
    D_801408EC.vz = cc;
    p = (Unk1408C0 *) ((u8 *) &D_801408EC - 0x2C);
    n = p->unk1A;
    u = (u16) p->unk1A;
    if (n != 0) {
        c = u - 1;
        t = (s16) p->unk1C;
        p->unk1A = c;
        D_800EC2A0_player.unk30 = t / 2;
        D_800EC2A0_player.unk38 = p->unk20;
        p->unk1C = t * 7 / 8;
        p->unk1E = p->unk1E * 7 / 8;
        p->unk20 = p->unk20 * 7 / 8;
        if ((c & 3) == 0) {
            D_800AE9D0 = D_800AE9D0 * 5 + 1;
            sp18.vx = a + (((D_800AE9D0 >> 8) - 0x80) * 2);
            D_800AE9D0 = D_800AE9D0 * 5 + 1;
            sp18.vy = b - (D_800AE9D0 >> 8);
            D_800AE9D0 = D_800AE9D0 * 5 + 1;
            sp18.vz = cc + (((D_800AE9D0 >> 8) - 0x80) * 2);
            func_8013E500(&sp18, &D_801408EC, 1, 8, 0x20);
        }
    }
}
