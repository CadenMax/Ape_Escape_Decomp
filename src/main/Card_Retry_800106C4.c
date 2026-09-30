#include "ctx.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
} Struct800E3940;

extern Struct800E3940 D_800E3940_card;
extern void Card_Request_80010000(s16 arg0, s32 arg1);

s32 Card_Retry_800106C4(void) {
    s16 tries;

    tries = D_800E3940_card.unk8 + 1;
    D_800E3940_card.unk8 = tries;
    if (tries >= 6) {
        D_800E3940_card.unk0 = -1;
        D_800E3940_card.unk8 = 0;
    } else {
        Card_Request_80010000(D_800E3940_card.unk4, 0);
    }
    return 0;
}
