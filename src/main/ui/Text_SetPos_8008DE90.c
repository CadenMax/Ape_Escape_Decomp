#include "ctx.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
} Struct800DF8D0;

extern Struct800DF8D0 D_800DF8D0_textPos;

// Sets the pen position for Text_Print_8008DEA8.
void Text_SetPos_8008DE90(s16 x, s16 y) {
    D_800DF8D0_textPos.unk0 = x;
    D_800DF8D0_textPos.unk4 = x;
    D_800DF8D0_textPos.unk2 = y;
}
