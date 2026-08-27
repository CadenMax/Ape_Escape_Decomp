#include "ctx.h"

typedef struct {
    u8 pad[0x1E];
    u8 unk1E;
    u8 unk1F;
    s16 unk20;
    s16 unk22;
    s16 unk24;
} Unk80170F00;

extern Unk80170F00 D_80170F00;

extern s32 func_80127024(void);
extern s16 func_80126E28(s32, s16);
extern s32 func_801245F4(s32, s32, s32);

s16 func_80128E5C(u8 arg0, u8 arg1, u8 arg2, s16 arg3, s16 arg4, s16 arg5) {
    Unk80170F00 *p = &D_80170F00;
    u8 id = arg0;

    if (func_80127024() != 0) {
        return -1;
    }
    if (arg0 & 0x80) {
        id = arg0 & 0x7F;
        p->unk1F = 1;
    }
    p->unk22 = func_80126E28(0x1000, arg3);
    p->unk24 = func_80126E28(0x1000, arg4);
    p->unk20 = arg5;
    p->unk1E = 1;
    return func_801245F4(id, arg1, arg2);
}
