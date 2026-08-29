#include "ctx.h"

typedef struct {
    u8 unk00[0x70];
    u8 unk70[0x8];
    u8 unk78;
} UnkStruct8013EC5C;

extern UnkStruct8013EC5C D_801421C0;
extern void func_8013D440(s32, void*, void*);

void func_8013EC5C(void) {
    func_8013D440(3, &D_801421C0, &D_801421C0.unk70);
    D_801421C0.unk78 = 0;
}
