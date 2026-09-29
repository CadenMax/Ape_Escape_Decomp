#include "ctx.h"

typedef struct Struct80084990 {
    u8 unk0;
    u8 unk1;
} Struct80084990;

typedef struct UnkD_800EC410 {
    u8 pad[0x8172];
    s16 unk8172;
} UnkD_800EC410;

extern UnkD_800EC410 D_800EC410;
extern Struct80084990 *func_800963C8(void);
extern s32 Save_RoomCoinTaken_800849D4(s32);

void func_80084A34(u16 arg0) {
    Struct80084990 *base;
    s32 i;

    base = func_800963C8();
    if ((D_800EC410.unk8172 < 0x7F) && (Save_RoomCoinTaken_800849D4(arg0 & 0xFFFF) == 0)) {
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
