#include "ctx.h"
#include "player.h"

typedef struct Obj88 {
    char pad0[0x18];
    u16 unk18;
    char pad1A[0x20 - 0x1A];
    u16 unk20;
} Obj88;

typedef struct Obj {
    char pad0[0x24];
    u16 unk24;
    char pad26[0x2C - 0x26];
    u16 unk2C;
    char pad2E[0x50 - 0x2E];
    u32 unk50;
    char pad54[0x5C - 0x54];
    s16 unk5C;
    char pad5E[0x7F - 0x5E];
    s8 unk7F;
    s8 unk80;
    char pad81[0x88 - 0x81];
    Obj88 *unk88;
    char pad8C[0xE0 - 0x8C];
    s32 unkE0;
} Obj;

extern Player D_800EC2A0_player;
extern s32 func_800567D8(Obj *, s32, s32, s32);
extern void func_80051E54(Obj *);
extern void Obj_TurnToward_8005687C(Obj *, s16, s16, s32, s32);
extern void Obj_PlaySE_80055424(Obj *, s32);
extern void func_80052884(Obj *);
extern void func_8013E1D0(Obj *);

void func_8013E1F4(Obj *arg0, s32 arg1) {
    u32 temp_s1;

    temp_s1 = arg0->unk50 >> 0x1C;
    if (temp_s1 == 0xB) {
        if ((func_800567D8(arg0, 0xB4, 0, 0) != 0) && (arg1 == 0)) {
            arg0->unk80 = temp_s1;
            arg0->unk7F = 8;
            arg0->unk5C = arg0->unk88->unk20;
            func_80051E54(arg0);
            Obj_TurnToward_8005687C(arg0, D_800EC2A0_player.posX - arg0->unk24, D_800EC2A0_player.posZ - arg0->unk2C, 0, 0x1000);
            Obj_PlaySE_80055424(arg0, 0x67);
            arg0->unkE0 = arg0->unkE0 & ~1;
            return;
        }
        func_80052884(arg0);
        arg0->unk80 = 5;
        arg0->unk7F = 6;
        arg0->unk5C = arg0->unk88->unk18;
        func_8013E1D0(arg0);
    }
}
