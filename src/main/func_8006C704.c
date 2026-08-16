#include "ctx.h"

typedef struct {
    u16 unk0;
    s16 unk2;
    u16 unk4;
} Struct800BAE44;

extern Struct800BAE44 D_800BAE44;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
} Struct8006C704Arg;

void func_8006C704(Struct8006C704Arg *arg0) {
    D_800BAE44.unk0 = arg0->unk0;
    D_800BAE44.unk2 = arg0->unk4 - 0x40;
    *((u8 *)&D_800BAE44 - 4) = 0x1E;
    D_800BAE44.unk4 = arg0->unk8;
}
