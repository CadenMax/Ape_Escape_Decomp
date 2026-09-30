#include "ctx.h"

typedef struct Unk8013EDB8 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
} Unk8013EDB8;

s32 Gimmick_ShuttleInit_8013EDB8(Unk8013EDB8 *arg0) {
    arg0->unk16 = -1;
    arg0->unk2 = 0;
    arg0->unk6 = 0;
    return 0;
}
