#include "ctx.h"

typedef struct Actor {
    char pad0[0x5C];
    /* 0x5C */ s16 unk5C;
    char pad5E[0x7F - 0x5E];
    /* 0x7F */ s8 unk7F;
    /* 0x80 */ u8 unk80;
    char pad81[0x88 - 0x81];
    /* 0x88 */ u16 *unk88;
    char pad8C[0xE0 - 0x8C];
    /* 0xE0 */ s32 unkE0;
} Actor;

extern s16 func_8013D000(void);
extern void Obj_Countdown_800558AC(Actor *, s32);
extern void func_8013F368(Actor *);

void func_8013F5FC(Actor *arg0) {
    if (arg0->unkE0 & 1) {
        if ((arg0->unk80 == 7) && (func_8013D000() != 0)) {
            arg0->unk80 = 1;
            arg0->unk7F = 0;
            arg0->unkE0 &= ~1;
            arg0->unk5C = *arg0->unk88;
            Obj_Countdown_800558AC(arg0, 0x3C);
            return;
        }
        func_8013F368(arg0);
    }
}
