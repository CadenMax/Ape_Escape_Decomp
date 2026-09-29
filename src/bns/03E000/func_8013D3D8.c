#include "ctx.h"

typedef struct AnimFrame {
    u16 frame;
    u16 unk02;
} AnimFrame;

typedef struct Entity {
    char unk00[0x24];
    s32 unk24;
    char unk28[0x4];
    s32 unk2C;
    char unk30[0x2C];
    u16 unk5C;
    char unk5E[0x21];
    u8 unk7F;
    u8 unk80;
    char unk81[0x7];
    AnimFrame *unk88;
} Entity;

extern s32 Player_WithinXZ_80057114(s32, s32, s32);
extern void Obj_PlaySE_80055424(Entity *, s32);
extern void func_80057524(Entity *, s32, s32, s32, s32);

void func_8013D3D8(Entity *arg0) {
    s32 temp_s1;

    if (arg0->unk80 != 2) {
        temp_s1 = arg0->unk5C - arg0->unk88[arg0->unk7F].frame;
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
