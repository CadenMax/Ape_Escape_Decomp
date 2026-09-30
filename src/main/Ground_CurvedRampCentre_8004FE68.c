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

s32 Ground_CurvedRampCentre_8004FE68(Trigger *arg0, Pos *arg1) {
    switch (arg0->unk10) {
    case 0x46:
        arg1->unk0 = arg0->unk0 + arg0->unk6;
        arg1->unk4 = arg0->unk4 + arg0->unkA;
        break;
    case 0x47:
        arg1->unk0 = arg0->unk0 + arg0->unk6;
        arg1->unk4 = arg0->unk4 - arg0->unkA;
        break;
    case 0x48:
        arg1->unk0 = arg0->unk0 - arg0->unk6;
        arg1->unk4 = arg0->unk4 - arg0->unkA;
        break;
    case 0x49:
        arg1->unk0 = arg0->unk0 - arg0->unk6;
        arg1->unk4 = arg0->unk4 + arg0->unkA;
        break;
    }
    return 0;
}
