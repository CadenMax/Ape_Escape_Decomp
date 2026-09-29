#include "ctx.h"

typedef struct UnkSub {
    u8 pad0[6];
    u16 unk6;
} UnkSub;

typedef struct Actor {
    /* 0x00 */ UnkSub *unk0;
    /* 0x04 */ u8 pad4[0x24 - 0x04];
    /* 0x24 */ s32 unk24;
    /* 0x28 */ u8 pad28[0x60 - 0x28];
    /* 0x60 */ s32 unk60;
    /* 0x64 */ u8 pad64[0x70 - 0x64];
    /* 0x70 */ u16 unk70;
    /* 0x72 */ u8 pad72[0x84 - 0x72];
    /* 0x84 */ u8 unk84;
    /* 0x85 */ u8 pad85[0xA0 - 0x85];
    /* 0xA0 */ s16 unkA0;
    /* 0xA2 */ u8 padA2[0xD0 - 0xA2];
    /* 0xD0 */ s32 unkD0;
    /* 0xD4 */ u8 padD4[0xE0 - 0xD4];
    /* 0xE0 */ u32 unkE0;
} Actor;

typedef struct UnkEC410Elem {
    u8 pad[0x4078];
} UnkEC410Elem;

typedef struct UnkEC410 {
    /* 0x00 */ u32 unk0;
    /* 0x04 */ u8 pad4[0xC - 0x4];
    /* 0x0C */ s32 unkC;
    /* 0x10 */ u8 pad10[0x80 - 0x10];
    /* 0x80 */ UnkEC410Elem unk80[1];
} UnkEC410;

extern UnkEC410 D_800EC410;
extern s32 D_800E7DC0[1];

extern void func_80030200(s32 *, s32 *);
extern s16 func_80056C78(void *, s32, s32, s32);
extern void func_8001F624(s32 *, s32, s32, s32);
extern void func_800518CC(Actor *);
extern void Model_PoseBones_800157A0(Actor *, s32);
extern void func_800516F8(Actor *);
extern void func_80051760(Actor *);
extern void Model_ProjectVerts_80016A80(Actor *);
extern void func_8001D4C8(s32 *, u16);
extern void func_8001D550(s32 *, s32 *, Actor *);
extern void func_80051AC4(s32 *, s32 *, Actor *, s32);

void func_80051C20(Actor *arg0) {
    s32 var_a3;
    s32 t;
    u8 temp;

    func_80030200(&arg0->unk60, &arg0->unk60);
    if (arg0->unkA0 > 0) {
        func_8001F624(&arg0->unk24, func_80056C78(arg0, 0, 0, 0), arg0->unkA0, arg0->unkD0);
    }
    func_800518CC(arg0);
    Model_PoseBones_800157A0(arg0, 3);
    if ((arg0->unkE0 >> 0xD) & 1) {
        func_800516F8(arg0);
    }
    if (arg0->unk70 != 0xFFFF) {
        func_80051760(arg0);
    }
    Model_ProjectVerts_80016A80(arg0);
    if ((arg0->unkE0 >> 0x1A) & 1) {
        func_8001D4C8(D_800E7DC0, arg0->unk0->unk6);
        func_8001D550((s32 *)&D_800EC410.unk80[D_800EC410.unkC], D_800E7DC0, arg0);
        return;
    }
    temp = arg0->unk84;
    if (temp != 0) {
        t = D_800EC410.unk0 % 5;
        if (t >= 3) {
            t = 5 - t;
        }
        var_a3 = (t * 255) / 2;
        arg0->unk84 = temp - 1;
    } else {
        var_a3 = 0;
    }
    func_80051AC4((s32 *)&D_800EC410.unk80[D_800EC410.unkC], D_800E7DC0, arg0, var_a3);
}
