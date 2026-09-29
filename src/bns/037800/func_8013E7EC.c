#include "ctx.h"

typedef struct Sub {
    char pad0[4];
    u16 unk4;
} Sub;

typedef struct Ent {
    char pad0[0x5C];
    s16 unk5C;
    char pad5E[0x7F - 0x5E];
    s8 unk7F;
    s8 unk80;
    char pad81[7];
    Sub *unk88;
} Ent;

extern u16 D_800AE9D0;
extern void Obj_Countdown_800558AC(Ent *, int);

void func_8013E7EC(Ent *arg0) {
    u16 temp;

    arg0->unk80 = 4;
    arg0->unk7F = 1;
    temp = (D_800AE9D0 * 5) + 1;
    D_800AE9D0 = temp;
    arg0->unk5C = arg0->unk88->unk4;
    Obj_Countdown_800558AC(arg0, (temp >> 0xA) + 0x1E);
}
