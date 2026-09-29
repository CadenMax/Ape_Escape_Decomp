#include "ctx.h"

typedef struct {
    char pad0[0x30];
    s32 unk30;
    s32 unk34;
    s32 unk38;
    char pad3C[0x22];
    u16 unk5E;
} Player;

typedef struct {
    char pad0[0x815A];
    u16 unk815A;
} GameState;

typedef struct {
    char pad0[0x18];
    s16 unk18;
    s16 unk1A;
} Snd;

extern Player D_800EC2A0_player;
extern GameState D_800EC410;
extern s32 D_800E5538;
extern Snd D_800F5290;

extern int abs(int);
extern void Sound_StopSE_80088144(s32, s32);
extern s16 func_800879B8(s32, s32);

void func_80068C20(void) {
    s32 id = 0;

    if (D_800EC2A0_player.unk5E == 0x47) {
        if (D_800EC410.unk815A != 0xB) {
            id = 0x73;
            if (D_800E5538 & 0xA)
                id = 0x3F;
        }
    } else {
        if (abs(D_800EC2A0_player.unk30) + abs(D_800EC2A0_player.unk34) + abs(D_800EC2A0_player.unk38) >= 9)
            id = 0x73;
    }
    if (id == 0) {
        id = -1;
        if (D_800F5290.unk18 != -1) {
            Sound_StopSE_80088144(D_800F5290.unk1A, D_800F5290.unk18);
            D_800F5290.unk18 = id;
            D_800F5290.unk1A = id;
        }
    } else if (D_800F5290.unk1A != id) {
        if (D_800F5290.unk18 != -1)
            Sound_StopSE_80088144(D_800F5290.unk1A, D_800F5290.unk18);
        D_800F5290.unk18 = func_800879B8(0, id);
        if (D_800F5290.unk18 != -1)
            D_800F5290.unk1A = id;
    }
}
