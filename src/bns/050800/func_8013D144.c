#include "ctx.h"

typedef struct Unk88Entry {
    u16 unk0;
    u16 unk2;
} Unk88Entry;

typedef struct Obj8013D144 {
    char pad0[0x24];
    u16 unk24;
    char pad26[0x2C - 0x26];
    u16 unk2C;
    char pad2E[0x5C - 0x2E];
    u16 unk5C;
    char pad5E[0x7F - 0x5E];
    u8 unk7F;
    char pad80[0x88 - 0x80];
    Unk88Entry *unk88;
} Obj8013D144;

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

extern s16 func_80056C78(Obj8013D144 *, s32, s32, s32);
extern void func_800702E4(Vec3s *, void *, s32, s32, s32);
extern void Obj_PlaySE_80055424(Obj8013D144 *, s32);
extern u8 D_80141850[];

void func_8013D144(Obj8013D144 *arg0) {
    Vec3s sp18;

    if (arg0->unk7F == 3 && arg0->unk5C == arg0->unk88[arg0->unk7F].unk0 + 0x1F) {
        sp18.x = arg0->unk24;
        sp18.y = func_80056C78(arg0, 0, 0, 0);
        sp18.z = arg0->unk2C;
        func_800702E4(&sp18, D_80141850, 1, 0, 0);
        Obj_PlaySE_80055424(arg0, 0x4B);
    }
}
