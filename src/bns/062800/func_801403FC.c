#include "ctx.h"

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

typedef struct AnimEntry {
    u16 unk0;
    u16 unk2;
} AnimEntry;

typedef struct Actor {
    u8 pad0[0x5C];
    u16 unk5C;
    u8 pad5E[0x74 - 0x5E];
    Vec3s *unk74;
    Vec3s *unk78;
    u8 pad7C[0x7F - 0x7C];
    u8 unk7F;
    u8 pad80[0x88 - 0x80];
    AnimEntry *unk88;
    u8 pad8C[0xCB - 0x8C];
    s8 unkCB;
    u8 padCC[0xDE - 0xCC];
    u8 unkDE;
} Actor;

extern s32 D_80145D38;

extern void func_80140398(s32 arg0, s32 arg1);
extern void func_80058240(Actor *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
extern void Obj_PlaySE_80055424(Actor *arg0, s32 arg1);
extern void func_801400B4(Actor *arg0, s32 arg1);
extern u8 func_8013D54C(s32 arg0, s32 arg1, Vec3s *arg2, Vec3s *arg3, s32 arg4);

void func_801403FC(Actor *arg0) {
    s32 temp_s3;
    Vec3s *temp_s1;
    Vec3s *temp_s2;

    temp_s2 = arg0->unk74;
    temp_s3 = arg0->unk5C - arg0->unk88[arg0->unk7F].unk0;
    temp_s1 = arg0->unk78;
    if (D_80145D38 != 0) {
        func_80140398((s32) temp_s2, 0);
        func_80140398((s32) temp_s1, 0);
    }
    if ((u32) (temp_s3 - 0x30) < 0x1DU) {
        func_80058240(arg0, 0xFA, (temp_s2->x + temp_s1->x) >> 1, (temp_s2->y + temp_s1->y) >> 1, (temp_s2->z + temp_s1->z) >> 1, 1, 0x203);
        if (temp_s3 == 0x37) {
            Obj_PlaySE_80055424(arg0, 0x1A);
        }
        if (temp_s3 == 0x41) {
            func_801400B4(arg0, D_80145D38);
        }
        arg0->unkDE = func_8013D54C(0, arg0->unkCB, temp_s2, temp_s1, arg0->unkDE);
    }
}
