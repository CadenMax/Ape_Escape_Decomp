#include "ctx.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s32 unk4;
    s16 unk8;
    s16 unkA;
    void *unkC;
} UnkD3940;

extern s16 D_8013AF7E_state;
extern UnkD3940 D_800E3940_card;
extern s32 Card_Request_80010000();

s32 MemCard_PocketStartCheck_8013D1BC(void) {
    D_8013AF7E_state = 0x13;
    Card_Request_80010000(8, 0);
    D_800E3940_card.unkC = (void *)0x80158000;
    D_800E3940_card.unk0 = 1;
    D_800E3940_card.unk8 = 0;
    Card_Request_80010000(0xA, 0, &D_800E3940_card);
    return 0;
}
