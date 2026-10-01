#include "ctx.h"

typedef struct {
    u8 pad0[0x5044];
    u8 *unk5044;
} Obj;

extern u8 D_801001A8_debugTextVtable[];
extern void func_80111D40(void);

void Banana_DebugTextDestroy_801070B0(Obj *obj, s32 flags) {
    obj->unk5044 = D_801001A8_debugTextVtable;
    if (flags & 1) {
        func_80111D40();
    }
}
