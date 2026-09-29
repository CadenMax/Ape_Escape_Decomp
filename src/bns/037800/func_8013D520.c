#include "ctx.h"

typedef struct {
    u16 a, b;
} Key;

typedef struct {
    u8 pad0[0x24];
    s32 unk24;
    u8 pad28[4];
    s32 unk2C;
    u8 pad30[0x2C];
    u16 unk5C;
    u8 pad5E[0x21];
    u8 unk7F;
    u8 unk80;
    u8 pad81[7];
    Key *unk88;
    u8 pad8C[0x54];
    u32 unkE0;
} Obj;

extern void func_8013D430(Obj *, s32, s32, s32);
extern void func_8013D4C8(Obj *);
extern s32 Player_WithinXZ_80057114(s32, s32, s32);
s32 func_8013D520(Obj *obj) {
    if (!((obj->unkE0 >> 11) & 1)) {
        switch (obj->unk80) {
        case 5:
            if (obj->unk5C == obj->unk88[obj->unk7F].a + 2) {
                func_8013D430(obj, 0x32, 1, 0x203);
            }
            break;
        case 1:
            func_8013D4C8(obj);
            if (Player_WithinXZ_80057114(obj->unk24, obj->unk2C, 0x400)) {
                func_8013D430(obj, 0, 0xB01, 0x200);
            }
            break;
        case 7:
        case 8:
        case 9:
        case 10:
            break;
        default:
            func_8013D430(obj, 0, 0xB01, 0x200);
            break;
        }
    }
}
