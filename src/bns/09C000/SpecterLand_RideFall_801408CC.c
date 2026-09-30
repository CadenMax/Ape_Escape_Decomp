#include "ctx.h"
#include "game.h"

typedef struct Struct801408CC {
    s8 unk00[0x36];
    s16 unk36;
} Struct801408CC;

typedef struct StructE7940 {
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0C;
    s32 unk10;
    s32 unk14;
} StructE7940;

extern StructE7940 D_800E7940;
extern Game D_800EC410;

extern void Pad_Vibrate_8001418C(s32, s32, s32);
extern void Game_Transition_8005D130(s32, s32, s32);

s32 SpecterLand_RideFall_801408CC(Struct801408CC *arg0) {
    Pad_Vibrate_8001418C(0, 1, 2);
    D_800E7940.unk14 += 0x10;
    D_800E7940.unk08 += D_800E7940.unk14;
    D_800E7940.unk00 += D_800E7940.unk0C / 2;
    D_800E7940.unk04 += D_800E7940.unk10 / 2;
    if (D_800E7940.unk08 >= 0x801) {
        Game_Transition_8005D130(0xA, D_800EC410.room, D_800EC410.entrance);
        arg0->unk36 = 2;
    }
    return 0;
}
