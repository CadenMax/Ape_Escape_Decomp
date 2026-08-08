#include "ctx.h"

typedef struct Unk800470EC {
    s32 unk00;
    s32 unk04;
} Unk800470EC;

extern void func_800470EC(Unk800470EC *);
extern s32 func_80047204(s32, Unk800470EC *);
extern void func_8004BAF8(s32, s32, s32, s32);
extern void func_80046DCC(s32);
extern s8 D_800E69AB;

s32 func_8004BB88(s32 arg0, s32 arg1, s32 arg2) {
    Unk800470EC sp10;
    s32 temp;

    func_800470EC(&sp10);
    temp = func_80047204(4, &sp10);
    func_8004BAF8(temp, arg0, 0, arg2);
    if (arg1 == 0) {
        func_80046DCC(temp);
        D_800E69AB = temp;
    }
    return temp;
}
