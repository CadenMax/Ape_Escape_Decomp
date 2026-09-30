#include "ctx.h"

typedef struct {
    s8 unk0;
    s8 unk1;
    s8 unk2;
} Unk8010E43C;

Unk8010E43C *CdIntToPos_8010E43C(s32 arg0, Unk8010E43C *arg1) {
    s32 total;
    s32 secs;
    s32 frames;
    s32 mins;
    s32 s;

    total = arg0 + 0x96;
    secs = total / 75;
    frames = total % 75;
    mins = secs / 60;
    s = secs % 60;
    arg1->unk2 = (frames / 10) * 16 + frames % 10;
    arg1->unk1 = (s / 10) * 16 + s % 10;
    arg1->unk0 = (mins / 10) * 16 + mins % 10;
    return arg1;
}
