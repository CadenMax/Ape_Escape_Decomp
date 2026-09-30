#include "ctx.h"

typedef struct Unk80140264 {
    /* 0x0 */ s16 unk0;
    /* 0x2 */ s16 unk2;
    /* 0x4 */ s16 unk4;
    /* 0x6 */ s16 unk6;
    /* 0x8 */ u16 unk8;
} Unk80140264;

s32 Gimmick_FightCutscenesInit_80140264(Unk80140264 *arg0) {
    arg0->unk6 = 0;
    arg0->unk2 = arg0->unk8;
    return 0;
}
