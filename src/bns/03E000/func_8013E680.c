#include "ctx.h"

typedef struct Actor {
    char pad0[0x80];
    u8 unk80;
    char pad81[0xE];
    u8 unk8F;
} Actor;

typedef struct D_801413F0_s {
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0C;
    s32 unk10;
    s32 unk14;
} D_801413F0_s;

extern D_801413F0_s D_801413F0;
extern u8 D_800E7861;

extern void Obj_Countdown_800558AC(Actor *, s32);
extern void Obj_PlaySE_80055424(Actor *, s32);
extern void func_80051E54(Actor *);
extern void func_8013E600(void);
extern void func_8013E5BC(Actor *);

void func_8013E680(Actor *arg0) {
    if (D_801413F0.unk14 != 0) {
        D_801413F0.unk14 = 0;
        switch (D_801413F0.unk00) {
        case 1:
            arg0->unk80 = 4;
            Obj_Countdown_800558AC(arg0, 0x14);
            Obj_PlaySE_80055424(arg0, 0xB1);
            goto block_8;
        case 2:
            arg0->unk80 = 5;
            if (D_800E7861 == 0) {
                Obj_Countdown_800558AC(arg0, 0x50);
                func_80051E54(arg0);
            } else {
                Obj_Countdown_800558AC(arg0, 5);
                arg0->unk8F = 0;
                func_8013E600();
            }
block_8:
            func_8013E5BC(arg0);
            break;
        }
    }
}
