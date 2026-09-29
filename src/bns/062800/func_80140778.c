#include "ctx.h"

typedef struct SubB {
    char pad[0x28];
    u16 unk28;
} SubB;

typedef struct Actor {
    char pad0[0x24];
    s16 unk24;
    s16 unk26;
    s16 unk28;
    s16 unk2A;
    s16 unk2C;
    char pad2E[0x5C - 0x2E];
    s16 unk5C;
    char pad5E[0x7F - 0x5E];
    u8 unk7F;
    u8 unk80;
    char pad81[0x88 - 0x81];
    SubB *unk88;
    char pad8C[0xB4 - 0x8C];
    s32 unkB4;
} Actor;

extern s32 D_80145D24;
extern void func_801405BC(Actor *, s32);
extern void func_80140610(Actor *, s32);
extern s32 func_8005830C(Actor *, s32);
extern void Obj_PlaySE_80055424(Actor *, s32);
extern s32 func_80058240(Actor *, s32, s16, s16, s32, s32, s32);
extern void func_80140554(Actor *);
extern void func_80052058(Actor *, s32);
extern void Obj_Countdown_800558AC(Actor *, s32);

void func_80140778(Actor *arg0) {
    u8 temp_v1;

    if (D_80145D24 != 0) {
        func_801405BC(arg0, 0xF);
        func_80140610(arg0, D_80145D24 < 0x1E);
        D_80145D24 -= 1;
        if (arg0->unk80 != 8) {
            if (func_8005830C(arg0, 0) == 6) {
                if (arg0->unk80 != 3) {
                    D_80145D24 = 0x1F;
                    arg0->unk80 = 8;
                    arg0->unk7F = 0xA;
                    arg0->unk5C = arg0->unk88->unk28;
                    Obj_PlaySE_80055424(arg0, 0xB5);
                }
            } else {
                arg0->unkB4 = func_80058240(arg0, 0xFA, arg0->unk24, (s16)(arg0->unk28 - 0x15E), arg0->unk2C, 0x401, 0x203);
            }
        }
        if (D_80145D24 != 0) {
            temp_v1 = arg0->unk80;
            if ((temp_v1 == 3) || (temp_v1 == 8)) {
                func_80140554(arg0);
                return;
            }
        }
        func_80052058(arg0, 0x1E);
        Obj_Countdown_800558AC(arg0, 0x78);
    }
}
