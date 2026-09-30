#include "ctx.h"
#include "zako.h"

typedef struct UnkSub {
    u8 pad0[6];
    u16 unk6;
} UnkSub;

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
extern void func_800518CC(Zako *);
extern void Model_PoseBones_800157A0(Zako *, s32);
extern void func_800516F8(Zako *);
extern void func_80051760(Zako *);
extern void Model_ProjectVerts_80016A80(Zako *);
extern void func_8001D4C8(s32 *, u16);
extern void func_8001D550(s32 *, s32 *, Zako *);
extern void func_80051AC4(s32 *, s32 *, Zako *, s32);

void func_80051C20(Zako *arg0) {
    s32 var_a3;
    s32 t;
    u8 temp;

    func_80030200((s32 *)&arg0->dir, (s32 *)&arg0->dir);
    if (arg0->unkA0 > 0) {
        func_8001F624(&arg0->posX, func_80056C78(arg0, 0, 0, 0), arg0->unkA0, arg0->unkD0);
    }
    func_800518CC(arg0);
    Model_PoseBones_800157A0(arg0, 3);
    if ((arg0->flags.w >> 0xD) & 1) {
        func_800516F8(arg0);
    }
    if (arg0->unk70 != 0xFFFF) {
        func_80051760(arg0);
    }
    Model_ProjectVerts_80016A80(arg0);
    if ((arg0->flags.w >> 0x1A) & 1) {
        func_8001D4C8(D_800E7DC0, ((UnkSub *)arg0->model)->unk6);
        func_8001D550((s32 *)&D_800EC410.unk80[D_800EC410.unkC], D_800E7DC0, arg0);
        return;
    }
    temp = arg0->hitFlash;
    if (temp != 0) {
        t = D_800EC410.unk0 % 5;
        if (t >= 3) {
            t = 5 - t;
        }
        var_a3 = (t * 255) / 2;
        arg0->hitFlash = temp - 1;
    } else {
        var_a3 = 0;
    }
    func_80051AC4((s32 *)&D_800EC410.unk80[D_800EC410.unkC], D_800E7DC0, arg0, var_a3);
}
