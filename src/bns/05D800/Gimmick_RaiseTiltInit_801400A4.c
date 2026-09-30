#include "ctx.h"

typedef struct Unk801400A4 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Unk801400A4;

s32 Gimmick_RaiseTiltInit_801400A4(Unk801400A4 *arg0) {
    arg0->unk2 = 4;
    arg0->unk6 = 0;
    return 0;
}
