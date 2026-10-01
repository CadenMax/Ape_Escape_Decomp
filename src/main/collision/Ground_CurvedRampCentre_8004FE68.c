#include "ctx.h"

typedef struct {
    s16 unk0;
    u8 pad2[0x2];
    s16 unk4;
    s16 unk6;
    u8 pad8[0x2];
    s16 unkA;
    u8 padC[0x4];
    u8 unk10;
} Trigger;

typedef struct {
    s32 unk0;
    s32 unk4;
} Pos;

s32 Ground_CurvedRampCentre_8004FE68(Trigger *obj, Pos *out) {
    switch (obj->unk10) {
    case 0x46:
        out->unk0 = obj->unk0 + obj->unk6;
        out->unk4 = obj->unk4 + obj->unkA;
        break;
    case 0x47:
        out->unk0 = obj->unk0 + obj->unk6;
        out->unk4 = obj->unk4 - obj->unkA;
        break;
    case 0x48:
        out->unk0 = obj->unk0 - obj->unk6;
        out->unk4 = obj->unk4 - obj->unkA;
        break;
    case 0x49:
        out->unk0 = obj->unk0 - obj->unk6;
        out->unk4 = obj->unk4 + obj->unkA;
        break;
    }
    return 0;
}
