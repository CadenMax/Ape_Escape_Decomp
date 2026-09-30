#include "ctx.h"

typedef struct Unk80143524 {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
} Unk80143524;

s32 Gimmick_SpinStartInit_80143524(Unk80143524 *self) {
    self->unk2 = 0;
    self->unk6 = 0;
    return 0;
}
