#include "ctx.h"

typedef struct Entry {
    s32 unk0;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
} Entry;

extern Entry D_8013FCD8_scorePopups[];

void GalaxyMonkey_SpawnScorePopup_8013829C(s16 x, s16 y, s32 text, s32 player) {
    Entry *popup;
    s32 i;

    for (popup = D_8013FCD8_scorePopups, i = 0; i < 6; popup++, i++) {
        if (popup->unk8 <= 0) {
            popup->unk0 = text;
            popup->unk4 = x;
            popup->unk6 = y;
            popup->unk8 = 0x3C;
            popup->unkA = (s16) (((0xF1 - player) << 6) | 0x37);
            return;
        }
    }
}
