#include "ctx.h"

typedef struct {
    u8 pad0[0x10];
    u16 unk10;
    u16 unk12;
    u16 unk14;
    u8 pad16[0x1A - 0x16];
    u16 unk1A;
    u8 pad1C[0x40 - 0x1C];
    u16 unk40;
    u16 unk42;
    u16 unk44;
} ScratchStruct;

typedef struct {
    u8 pad0[0x1A];
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
    u8 pad20[0x30 - 0x20];
    u8 unk30;
    u8 unk31;
    u8 pad32[0x40 - 0x32];
    s32 unk40;
    s32 unk44;
    s32 unk48;
    s32 unk4C;
    u8 pad50[0x60 - 0x50];
    s32 unk60;
    SVECTOR unk64;
} Struct80048DF0;

extern s32 Math_AngleXZ_80046360(s32 arg0, s32 arg1);
extern s32 func_80047380(void *arg0);
extern u32 D_800E5560;

void func_80048DF0(Struct80048DF0 *arg0) {
    ScratchStruct *sc;

    sc = (ScratchStruct *)0x1F800000;
    arg0->unk48 = Math_AngleXZ_80046360(-(s16)sc->unk40, -(s16)sc->unk44);
    arg0->unk4C = (arg0->unk40 - arg0->unk48 + 0x1000) % 0x1000;
    if (arg0->unk4C > 0x800) {
        arg0->unk4C -= 0x1000;
    }
    func_80047380(arg0);
    if ((u16)D_800E5560 >= 0x65) {
        arg0->unk31 += (arg0->unk31 < 0xFF);
    } else {
        arg0->unk31 = 0;
    }
    if (D_800E5560 == 0 && arg0->unk1A == (s16)sc->unk10 &&
        arg0->unk1C == (s16)sc->unk1A && arg0->unk1E == (s16)sc->unk14) {
        arg0->unk30 += (arg0->unk30 < 0xFF);
    } else {
        arg0->unk30 = 0;
    }
    arg0->unk60 = ((s16)sc->unk44 * arg0->unk64.vx -
                   (s16)sc->unk40 * arg0->unk64.vz) >> 12;
    arg0->unk64 = *(SVECTOR *)&sc->unk40;
}
