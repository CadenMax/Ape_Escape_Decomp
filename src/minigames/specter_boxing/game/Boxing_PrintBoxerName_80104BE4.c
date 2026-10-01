#include "ctx.h"

typedef struct {
    s16 posCmd;                         // 0xFF03 (-0xFD): text code FF0n = set position from the next two halfwords, then clut + n
    s16 x;                              // text x (centring flags in bits 14/15)
    s16 y;                              // text y
    s16 str[17];
} Msg;

extern u8 *D_800BCE4C_hudOt;
extern u8 D_8012C518_fontGlyphs[];
extern s16 D_800BCE2C_textClut;
extern s16 D_800BCE18_textTpage;
extern u8 *D_8012F044_boxerNames[];
extern void Boxing_DrawText_80102150(Msg *, u8 *, u8 *, s32, s32, s32);

void Boxing_PrintBoxerName_80104BE4(s16 x, s16 y, s16 id) {
    Msg m;
    u8 *s;
    s16 i;
    u8 c;

    s = D_8012F044_boxerNames[id];
    i = 0;
    do {
        c = *s++;
        if (c == 0) {
            goto done;
        }
        (&m.posCmd)[i + 3] = c;
        i++;
    } while (i < 15);
done:
    (&m.posCmd)[i + 3] = -1;
    m.posCmd = -0xFD;
    m.x = x;
    m.y = y;
    Boxing_DrawText_80102150(&m, D_800BCE4C_hudOt + 0x38, D_8012C518_fontGlyphs, 0, D_800BCE2C_textClut, D_800BCE18_textTpage);
}

