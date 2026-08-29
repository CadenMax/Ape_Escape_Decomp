#include "ctx.h"

typedef struct Unk80140234A {
    s32 unk00[9];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
} Unk80140234A;

typedef struct Unk80140234B {
    s16 unk0;
    s16 unk2;
    s16 unk4;
} Unk80140234B;

typedef struct Unk80140234C {
    s32 pad[29];
    Unk80140234B *unk74;
} Unk80140234C;

void func_80140234(Unk80140234A *arg0, Unk80140234C *arg1) {
    Unk80140234B *temp_v1;

    temp_v1 = arg1->unk74;
    arg0->unk24 = temp_v1->unk0;
    arg0->unk28 = temp_v1->unk2 + 0xBE;
    arg0->unk2C = temp_v1->unk4;
}
