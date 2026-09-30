#include "ctx.h"

typedef struct Entry {
    s32 unk0;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
} Entry;

extern Entry D_8013FCD8[];

void GalaxyMonkey_SpawnScorePopup_8013829C(s16 arg0, s16 arg1, s32 arg2, s32 arg3) {
    Entry *p;
    s32 i;

    for (p = D_8013FCD8, i = 0; i < 6; p++, i++) {
        if (p->unk8 <= 0) {
            p->unk0 = arg2;
            p->unk4 = arg0;
            p->unk6 = arg1;
            p->unk8 = 0x3C;
            p->unkA = (s16) (((0xF1 - arg3) << 6) | 0x37);
            return;
        }
    }
}
