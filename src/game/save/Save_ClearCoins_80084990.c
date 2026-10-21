#include "ctx.h"

typedef struct Struct80084990 {
    u8 room;                            // room whose coin was taken; 0xFF ends
    u8 unk1;
} Struct80084990;

extern Struct80084990 *Save_GetCoinTable_800963C8(void);

void Save_ClearCoins_80084990(void) {
    s32 i;
    Struct80084990 *p;

    p = Save_GetCoinTable_800963C8();

    for (i = 0; i < 0x80; i++) {
        p[i].room = 0xFF;
        p[i].unk1 = 0;
    }
}
