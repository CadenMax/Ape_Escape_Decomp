#include "ctx.h"

typedef struct Sub8013 {
    u16 unk0;
    u16 unk2;
} Sub8013;

typedef struct Entity8013 {
    char pad0[0x24];
    u16 unk24;
    char pad26[0x2C - 0x26];
    u16 unk2C;
    char pad2E[0x5C - 0x2E];
    u16 unk5C;
    char pad5E[0x7F - 0x5E];
    u8 unk7F;
    u8 unk80;
    char pad81[0x88 - 0x81];
    Sub8013 *unk88;
    char pad8C[0x96 - 0x8C];
    u16 unk96;
    char pad98[0x9A - 0x98];
    u16 unk9A;
    char pad9C[0x9E - 0x9C];
    u16 unk9E;
    char padA0[0xA8 - 0xA0];
    s16 unkA8;
    char padAA[0xB0 - 0xAA];
    s16 unkB0;
    char padB2[0xDD - 0xB2];
    u8 unkDD;
} Entity8013;

extern s32 func_8013E998(Entity8013 *);
extern s32 func_8013E9C8(Entity8013 *);
extern void func_8005698C(Entity8013 *);
extern void Obj_TurnToward_8005687C(Entity8013 *, s16, s16, s32, s32);
extern s32 func_8013E9F8(Entity8013 *);
extern void func_8013E7B8(Entity8013 *);
extern void func_8013EA34(Entity8013 *);
extern s32 func_800572EC(Entity8013 *);
extern s32 func_8005830C(Entity8013 *, s32);
extern void Obj_Countdown_800558AC(Entity8013 *, s32);
extern void func_8013E8A4(Entity8013 *);

void func_8013EA88(Entity8013 *arg0) {
    if (func_8013E998(arg0) != 0) {
        if (func_8013E9C8(arg0) != 0) {
            func_8005698C(arg0);
            arg0->unkA8 = 1;
        } else {
            Obj_TurnToward_8005687C(arg0, (s16)(arg0->unk9A - arg0->unk24), (s16)(arg0->unk9E - arg0->unk2C), 0, arg0->unkB0);
            arg0->unkA8 = 0;
            if (func_8013E9F8(arg0) != 0) {
                arg0->unk80 = 5;
                arg0->unk7F = 4;
                arg0->unk5C = arg0->unk88[4].unk0;
            }
        }
        if (arg0->unk5C == arg0->unk88[arg0->unk7F].unk0 + 8) {
            func_8013E7B8(arg0);
        }
    } else {
        arg0->unk96 = arg0->unk96 + arg0->unkA8;
        func_8013EA34(arg0);
        if (arg0->unkDD == 0) {
            if (func_800572EC(arg0) != 0) {
                arg0->unkDD = 1;
            }
        }
    }
    if (func_8005830C(arg0, 0) == 6) {
        arg0->unk80 = 4;
        Obj_Countdown_800558AC(arg0, 0x1E);
        return;
    }
    func_8013E8A4(arg0);
}
