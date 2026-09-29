#include "ctx.h"

typedef struct Vec3s {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
    /* 0x04 */ s16 z;
} Vec3s;

typedef struct Actor801400B4 {
    /* 0x00 */ u8 unk00[0x28];
    /* 0x28 */ u16 unk28;
    /* 0x2A */ u8 unk2A[0x74 - 0x2A];
    /* 0x74 */ Vec3s *unk74;
} Actor801400B4;

extern u8 D_801449D8[];
extern u8 D_801449F0[];
extern u16 D_800AE9D0;

extern void func_80070310(Vec3s *, void *);
extern void Obj_PlaySE_80055424(Actor801400B4 *, s32);
extern void func_800553EC(Actor801400B4 *, s32);
extern void func_8006B5D0(s16, s16, s16);
extern void func_800702E4(Vec3s *, void *, s32, s32, s32);
extern void func_80083B78(s32, Vec3s *, s32, s32);

void func_801400B4(Actor801400B4 *arg0, s32 arg1) {
    Vec3s sp18;
    Vec3s *temp_s0;

    temp_s0 = arg0->unk74;
    sp18.x = temp_s0->x;
    sp18.y = arg0->unk28 - 0x5A;
    sp18.z = temp_s0->z;
    func_80070310(&sp18, D_801449D8);
    Obj_PlaySE_80055424(arg0, 0x79);
    func_800553EC(arg0, 2);
    func_8006B5D0(temp_s0->x, temp_s0->y, temp_s0->z);
    if (arg1 != 0) {
        func_800702E4(&sp18, &D_801449F0[0], 1, 0, 0);
        func_800702E4(&sp18, &D_801449F0[0x54], 1, 0, 0);
        func_800702E4(&sp18, &D_801449F0[0xA8], 1, 0, 0);
    }
    D_800AE9D0 = (D_800AE9D0 * 5) + 1;
    if ((D_800AE9D0 >> 8) & 1) {
        func_80083B78(1, &sp18, 3, 0);
    }
}
