#include "ctx.h"

typedef struct SubStruct {
    u16 unk0;
    u16 unk2;
} SubStruct;

typedef struct Entity {
    u8 pad00[0x5C];
    u16 unk5C;
    u8 pad5E[0x16];
    s32 unk74;
    s32 unk78;
    u8 pad7C[0x3];
    u8 unk7F;
    u8 pad80[0x8];
    SubStruct *unk88;
    u8 pad8C[0x3F];
    s8 unkCB;
    u8 padCC[0x12];
    u8 unkDE;
    u8 padDF[0x1];
    u32 unkE0;
} Entity;

extern s32 func_8013E500(Entity *, s32, s32, s32, s32);
extern void func_8013E654(Entity *, s32, s32);
extern void Obj_PlaySE_80055424(Entity *, s32);
extern s32 func_8013D54C(s32, s32, s32, s32, s32);
extern void func_8013E1F4(Entity *, s32);

void func_8013E6A4(Entity *e) {
    s32 var_s1;

    if (e->unk7F == 0xB) {
        var_s1 = func_8013E500(e, 0x14, 0x1F, 0x23, 0x14);
        if (e->unk5C == e->unk88[e->unk7F].unk0 + 0x23) {
            if (!(e->unkE0 & 1)) {
                Obj_PlaySE_80055424(e, 0x67);
            }
        }
        func_8013E654(e, -1, 0x1F);
    } else {
        var_s1 = 1;
        func_8013E500(e, 0, 0x24, 0x2B, 0x1A);
        func_8013E654(e, 0x23, -1);
    }
    e->unkDE = func_8013D54C(0, e->unkCB, e->unk78, e->unk74, e->unkDE);
    func_8013E1F4(e, var_s1);
}
