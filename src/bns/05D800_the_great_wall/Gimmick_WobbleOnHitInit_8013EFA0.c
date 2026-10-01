#include "ctx.h"

typedef struct UnkStruct8013EFA0 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} UnkStruct8013EFA0;

s32 Gimmick_WobbleOnHitInit_8013EFA0(UnkStruct8013EFA0 *self) {
    self->unk2 = 0;
    self->unk6 = 0;
    return 0;
}
