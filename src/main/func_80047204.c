#include "ctx.h"

typedef struct Vec4s {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} Vec4s;

typedef struct UnkB4E00 {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3[7];
    Vec4s unkA;
    u8 unk12[0x81];
    u8 unk93;
    u8 unk94[0x1C];
} UnkB4E00;

typedef struct Unk800E6990 {
    s16 unk0;
    u16 unk2;
} Unk800E6990;

extern UnkB4E00 *D_800B4E00_cameras;
extern Unk800E6990 D_800E6990_cameraCtl;

extern void func_80047124(UnkB4E00 *, s32);

s32 func_80047204(s32 arg0, Vec4s *arg1) {
    UnkB4E00 *base;
    s32 i;

    base = D_800B4E00_cameras;
    for (i = 0; i < 12; i++) {
        if (base[i].unk0 == 0) {
            base[i].unk0 = arg0;
            base[i].unkA = *arg1;
            base[i].unk2 = i;
            base[i].unk93 = 0xFF;
            func_80047124(&base[i], arg0);
            D_800E6990_cameraCtl.unk2++;
            return i;
        }
    }
    return 0;
}
