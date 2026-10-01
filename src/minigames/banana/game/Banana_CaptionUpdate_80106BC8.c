#include "ctx.h"

typedef struct {
    u8 pad0[0x2C54];
    s32 unk2C54;
    s8 *unk2C58;
    u8 unk2C5C;
    u8 unk2C5D;
    u8 unk2C5E;
    u8 unk2C5F;
    s8 unk2C60;
} Obj;

extern u16 D_80118CEC_captionHighlightColor;
extern void Banana_CaptionHighlight_80106A50(Obj *, u16);

s32 Banana_CaptionUpdate_80106BC8(Obj *o) {
    if (o->unk2C54 == 0) {
        return 0;
    }
    switch (o->unk2C5C) {
    default:
        return 1;
    case 0:
        if (--o->unk2C60 > 0) {
            return 1;
        }
        if (*o->unk2C58 == -1) {
            return 0;
        }
        o->unk2C60 = 0x30;
        o->unk2C5D += *o->unk2C58;
        o->unk2C58++;
        break;
    case 1:
        if (--o->unk2C60 > 0) {
            return 1;
        }
        if (*o->unk2C58 == -1) {
            o->unk2C54 = 0;
            o->unk2C5F = 0;
            return 0;
        }
        Banana_CaptionHighlight_80106A50(o, D_80118CEC_captionHighlightColor);
        break;
    }
    return 1;
}
