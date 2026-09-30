#include "ctx.h"
#include "game.h"

typedef struct Struct80084990 {
    u8 unk0;
    u8 unk1;
} Struct80084990;

extern Game D_800EC410_game;
extern Struct80084990 *Save_GetCoinTable_800963C8(void);
extern s32 Save_RoomCoinTaken_800849D4(s32);

void Save_AddRoomCoin_80084A34(u16 arg0) {
    Struct80084990 *base;
    s32 i;

    base = Save_GetCoinTable_800963C8();
    if ((D_800EC410_game.coins < 0x7F) && (Save_RoomCoinTaken_800849D4(arg0 & 0xFFFF) == 0)) {
        for (i = 0; i < 0x7F; i++) {
            if (base[i].unk0 == 0xFF) {
                base[i].unk0 = arg0;
                base[i].unk1 = 1;
                base[i + 1].unk0 = 0xFF;
                return;
            }
        }
    }
}
