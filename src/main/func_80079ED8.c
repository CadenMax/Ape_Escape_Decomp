#include "ctx.h"

typedef struct {
    char pad[0x813A];
    s16 unk813A;
} UnkStruct800EC410;

extern UnkStruct800EC410 D_800EC410;
extern void func_800469B0(s32 arg0);

void func_80079ED8(void) {
    func_800469B0((D_800EC410.unk813A * 255) / 48);
}
