#include "ctx.h"

typedef struct Entity {
    /* 0x00 */ u8 pad00[0x24];
    /* 0x24 */ s32 unk24;
    /* 0x28 */ s32 unk28;
    /* 0x2C */ s32 unk2C;
    /* 0x30 */ u8 pad30[0x2C];
    /* 0x5C */ u16 unk5C;
    /* 0x5E */ u8 pad5E[0x21];
    /* 0x7F */ u8 unk7F;
    /* 0x80 */ u8 unk80;
    /* 0x81 */ u8 pad81[0x7];
    /* 0x88 */ u16 *unk88;
} Entity;

extern s32 Player_WithinXZ_80057114(s32, s32, s32);
extern void Obj_PlaySE_80055424(Entity *, s32);
extern void func_80057524(Entity *, s32, s32, s32, s32);

void func_8013FDE0(Entity *arg0) {
    s32 temp_s1;

    if (arg0->unk80 != 2) {
        temp_s1 = arg0->unk5C - arg0->unk88[arg0->unk7F * 2];
        if (temp_s1 == 6) {
            if (Player_WithinXZ_80057114(arg0->unk24, arg0->unk2C, 0x800) != 0) {
                Obj_PlaySE_80055424(arg0, 0x68);
                return;
            }
        }
        if (temp_s1 == 0x15) {
            func_80057524(arg0, 5, 0, 0, 0);
        }
    }
}
