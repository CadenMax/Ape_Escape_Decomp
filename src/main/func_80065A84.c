#include "ctx.h"

typedef struct UnkEC2A0 {
    char pad0[0x50];
    u32 unk50;
    char pad54[0xEC - 0x54];
    s16 unkEC;
    char padEE[0x104 - 0xEE];
    s16 unk104;
    s16 unk106;
    char pad108[0x138 - 0x108];
    u16 unk138;
} UnkEC2A0;

typedef struct UnkAF040 {
    char pad0[0xC];
    s16 unkC;
    s16 unkE;
} UnkAF040;

extern UnkEC2A0 D_800EC2A0_player;
extern UnkAF040 D_800AF040[];
extern s32 PlayerCond_JumpPressed_80064B68(void);
extern int abs(int);

s32 func_80065A84(void) {
    s32 lim;

    if (PlayerCond_JumpPressed_80064B68() != 0) {
        if (((D_800EC2A0_player.unk138 >> 12) == 1) && ((D_800EC2A0_player.unk50 >> 28) == 0xA)) {
            return 1;
        }
        if (D_800EC2A0_player.unkEC >= 0) {
            lim = D_800AF040[D_800EC2A0_player.unkEC].unkC;
            return (abs(D_800EC2A0_player.unk106) <= lim) && (abs(D_800EC2A0_player.unk104) <= lim);
        }
    }
    return 0;
}
