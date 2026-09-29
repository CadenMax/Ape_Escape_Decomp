#include "ctx.h"

typedef struct {
    s16 vx, vy, vz, pad;
} SVec;

typedef struct Unk56 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u8 pad6[0x18 - 0x6];
    u16 unk18;
    u8 pad1A[0x38 - 0x1A];
} Unk56;

typedef struct GlobalTable {
    u8 unk0;
    u8 pad1[0x8134 - 0x1];
    u8 unk8134;
    u8 pad8135[0x8214 - 0x8135];
    Unk56 *unk8214;
    u8 pad8218[0x8260 - 0x8218];
    SVec unk8260;
} GlobalTable;

typedef struct Ctrl {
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
    s16 unk14;
    s16 unk16;
} Ctrl;

typedef struct {
    s16 x, y, z;
    s16 a, b, c;
} St;

typedef struct {
    u8 pad[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
} Player;

extern GlobalTable D_800EC410;
extern u16 D_800AE9D0;
extern u8 D_800E69C8;
extern Player D_800EC2A0_player;

extern void func_8013F6BC(s32, St *, s32);
extern void func_8006F2D4(SVec *, SVec *, s32);
extern s32 func_80046638(s32, s32, s32);
extern s16 func_800879B8(s32, s32);
extern void func_80087C0C(s32, s32, s32, void *);
extern void Sound_StopSE_80088144(s32, s32);

s32 func_8013F370(Ctrl *p) {
    Unk56 *sp;
    St st;
    SVec v0;
    SVec v1;
    s16 i;

    sp = &D_800EC410.unk8214[p->unk4];
    sp->unk18 |= 0x8000;
    st.x = sp->unk0;
    st.y = sp->unk2 + 0x100;
    st.z = sp->unk4;
    st.a = p->unkA;
    st.b = p->unkC;
    st.c = p->unkE;
    func_8013F6BC(p->unk8, &st, 0x80);
    for (i = 0; i < 6; i++) {
        v0.vx = sp->unk0 - p->unkA;
        v0.vy = sp->unk2 - ((p->unkC - 0x100) * i) / 6;
        v0.vz = sp->unk4;
        v1.vx = sp->unk0 + p->unkA;
        v1.vy = sp->unk2 - ((p->unkC - 0x100) * i) / 6;
        v1.vz = sp->unk4;
        func_8006F2D4(&v0, &v1, D_800EC410.unk0 * ((u16)(D_800AE9D0 = D_800AE9D0 * 5 + 1) >> 8));
        func_8006F2D4(&v0, &v1, D_800EC410.unk0 * ((u16)(D_800AE9D0 = D_800AE9D0 * 5 + 1) >> 8));
    }
    if (D_800EC410.unk8134 == 0x18 || D_800E69C8 == 1) {
        v0 = D_800EC410.unk8260;
    } else {
        v0.vx = D_800EC2A0_player.unk24;
        v0.vy = D_800EC2A0_player.unk28;
        v0.vz = D_800EC2A0_player.unk2C;
    }
    st.y = sp->unk2 - p->unkC / 2;
    if (func_80046638(v0.vx - st.x, v0.vy - st.y, v0.vz - st.z) < 0x1000) {
        if (p->unk16 < 0) {
            p->unk16 = func_800879B8(1, 0x66);
        } else {
            func_80087C0C(0x66, p->unk16, 0x1000, &st);
        }
    } else if (p->unk16 >= 0) {
        Sound_StopSE_80088144(0x66, p->unk16);
        p->unk16 = -1;
    }
    return 0;
}
