#include "ctx.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 str[17];
} Msg;

extern u8 *D_800BCE4C_hudOt;
extern u8 D_8012C518[];
extern s16 D_800BCE2C_textClut;
extern s16 D_800BCE18;
extern u8 *D_8012F044_boxerNames[];
extern void Boxing_DrawText_80102150(Msg *, u8 *, u8 *, s32, s32, s32);

void Boxing_PrintBoxerName_80104BE4(s16 arg0, s16 arg1, s16 arg2) {
    Msg m;
    u8 *s;
    s16 i;
    u8 c;

    s = D_8012F044_boxerNames[arg2];
    i = 0;
    do {
        c = *s++;
        if (c == 0) {
            goto done;
        }
        (&m.unk0)[i + 3] = c;
        i++;
    } while (i < 15);
done:
    (&m.unk0)[i + 3] = -1;
    m.unk0 = -0xFD;
    m.unk2 = arg0;
    m.unk4 = arg1;
    Boxing_DrawText_80102150(&m, D_800BCE4C_hudOt + 0x38, D_8012C518, 0, D_800BCE2C_textClut, D_800BCE18);
}

