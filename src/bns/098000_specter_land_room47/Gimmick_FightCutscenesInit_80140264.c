#include "ctx.h"

typedef struct Unk80140264 {
    s16 unk0; // 0x0
    s16 unk2; // 0x2
    s16 unk4; // 0x4
    s16 unk6; // 0x6
    u16 unk8; // 0x8
} Unk80140264;

s32 Gimmick_FightCutscenesInit_80140264(Unk80140264 *e) {
    e->unk6 = 0;
    e->unk2 = e->unk8;
    return 0;
}
