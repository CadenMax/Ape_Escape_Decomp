#include "ctx.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
} Struct800DF8D0;

extern Struct800DF8D0 D_800DF8D0;

/* Sets the pen position for Text_Print_8008DEA8. */
void Text_SetPos_8008DE90(s16 arg0, s16 arg1) {
    D_800DF8D0.unk0 = arg0;
    D_800DF8D0.unk4 = arg0;
    D_800DF8D0.unk2 = arg1;
}
