#include "ctx.h"

typedef struct {
    char pad0[0x104];
    s16 unk104;
    s16 unk106;
    char pad108[0x138 - 0x108];
    u16 unk138;
} Struct800EC2A0;

extern Struct800EC2A0 D_800EC2A0_player;
extern s32 PlayerCond_OnGround_80065344(void);

s32 func_80065964(void) {
    s32 ret;
    s32 x;
    s32 y;
    u16 flags;

    ret = 0;
    flags = D_800EC2A0_player.unk138;
    if (((flags >> 12) == 1) && (flags & 0xF)) {
        x = D_800EC2A0_player.unk104;
        y = D_800EC2A0_player.unk106;
        if (x < 0) {
            x = -x;
        }
        if (y < 0) {
            y = -y;
        }
        x += y;
        if (x < 0x200) {
            ret = PlayerCond_OnGround_80065344() != 0;
        }
    }
    return ret;
}
