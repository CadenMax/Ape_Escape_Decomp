#include "ctx.h"

typedef struct Frame {
    u16 unk0;
    u16 unk2;
} Frame;

typedef struct Entity {
    u8 pad0[0x24];
    u16 unk24;
    u8 pad26[6];
    u16 unk2C;
    u8 pad2E[0x2E];
    u16 unk5C;
    u8 pad5E[0x21];
    u8 unk7F;
    u8 unk80;
    u8 pad81[7];
    Frame *unk88;
    u8 pad8C[10];
    u16 unk96;
    u8 pad98[2];
    u16 unk9A;
    u8 pad9C[2];
    u16 unk9E;
    u8 padA0[8];
    u16 unkA8;
    u8 padAA[6];
    s16 unkB0;
    u8 padB2[0x2B];
    u8 unkDD;
} Entity;

extern s32 func_8013E6DC(Entity *);
extern s32 func_8013E70C(Entity *);
extern void func_8005698C(Entity *);
extern void Obj_TurnToward_8005687C(Entity *, s16, s16, s32, s32);
extern s32 func_8013E73C(Entity *);
extern void func_8013E4FC(Entity *);
extern void func_8013E778(Entity *);
extern s32 func_800572EC(Entity *);
extern s32 func_8005830C(Entity *, s32);
extern void Obj_Countdown_800558AC(Entity *, s32);
extern void func_8013E5E8(Entity *);

void func_8013E7CC(Entity *arg0) {
    if (func_8013E6DC(arg0) != 0) {
        if (func_8013E70C(arg0) != 0) {
            func_8005698C(arg0);
            arg0->unkA8 = 1;
        } else {
            Obj_TurnToward_8005687C(arg0, (s16)(arg0->unk9A - arg0->unk24), (s16)(arg0->unk9E - arg0->unk2C), 0, arg0->unkB0);
            arg0->unkA8 = 0;
            if (func_8013E73C(arg0) != 0) {
                arg0->unk80 = 5;
                arg0->unk7F = 4;
                arg0->unk5C = arg0->unk88[4].unk0;
            }
        }
        if (arg0->unk5C == arg0->unk88[arg0->unk7F].unk0 + 8) {
            func_8013E4FC(arg0);
        }
    } else {
        arg0->unk96 = arg0->unk96 + arg0->unkA8;
        func_8013E778(arg0);
        if (arg0->unkDD == 0) {
            if (func_800572EC(arg0) != 0) {
                arg0->unkDD = 1;
            }
        }
    }
    if (func_8005830C(arg0, 0) == 6) {
        arg0->unk80 = 4;
        Obj_Countdown_800558AC(arg0, 0x1E);
    } else {
        func_8013E5E8(arg0);
    }
}
