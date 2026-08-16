#include "ctx.h"

typedef struct Struct800BF034 {
    s8 unk0;
    s8 unk1;
    s16 unk2;
} Struct800BF034;

extern Struct800BF034 D_800BF034;

extern void func_8007F460(void);
extern void func_8005DD58(void);

void func_8007F5CC(s32 arg0) {
    s32 var_s0;

    var_s0 = arg0;
    D_800BF034.unk1 = 0;
    func_8007F460();
    if (var_s0 != 1) {
        var_s0 = 1;
        D_800BF034.unk1 = 1;
        D_800BF034.unk2 = var_s0;
    } else {
        D_800BF034.unk2 = 0xF;
        func_8005DD58();
    }
    D_800BF034.unk0 = var_s0;
}
