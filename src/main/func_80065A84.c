#include "ctx.h"
#include "player.h"

typedef struct UnkAF040 {
    char pad0[0xC];
    s16 unkC;
    s16 unkE;
} UnkAF040;

extern Player D_800EC2A0_player;
extern UnkAF040 D_800AF040[];
extern s32 PlayerCond_JumpPressed_80064B68(void);
extern int abs(int);

// // Player condition 49: R1/R2 newly pressed and either (zone kind 1 and contact kind 0xA) or the slope |unk104|, |unk106| within D_800AF040[unkEC].unkC. States 0x2F / 0x42 -> 8 with action 1 (jump).
s32 func_80065A84(void) {
    s32 lim;

    if (PlayerCond_JumpPressed_80064B68() != 0) {
        if (((D_800EC2A0_player.unk138 >> 12) == 1) && ((D_800EC2A0_player.contact >> 28) == 0xA)) {
            return 1;
        }
        if (D_800EC2A0_player.unkEC >= 0) {
            lim = D_800AF040[D_800EC2A0_player.unkEC].unkC;
            return (abs(D_800EC2A0_player.unk106) <= lim) && (abs(D_800EC2A0_player.unk104) <= lim);
        }
    }
    return 0;
}
