#include "ctx.h"

typedef struct {
    u8 unk0[0x812C];
    u16 unk812C;
    u8 pad812E[0x7E];
    s32 unk81AC;
} StructEC410;

typedef struct {
    u8 pad0[0xB4];
    u16 unkB4;
    u16 unkB6;
    u16 unkB8;
} Struct103000;

typedef struct {
    u8 pad0[0x18];
    void *unk18;
} StructF5170;

extern StructEC410 D_800EC410;
extern StructF5170 D_800F5170;
extern void *D_800B4E60;

extern void func_80015AE0(void *, s32);

void func_8007BD14(void) {
    Struct103000 *p = (Struct103000 *)0x80103000;

    if (D_800EC410.unk812C != 0x20) {
        func_80015AE0(&D_800F5170, D_800EC410.unk81AC);
        D_800F5170.unk18 = (void *)((u32 *)p + p->unkB8);
        D_800B4E60 = (void *)((u32 *)p + p->unkB4);
    }
}
