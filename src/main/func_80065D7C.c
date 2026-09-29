#include "ctx.h"

typedef struct Unk800EC2A0 {
    char unk0[0x124];
    s32 unk124;
} Unk800EC2A0;

extern int (*D_800B03DC)(void);
extern s32 D_800EC0DC;
extern Unk800EC2A0 D_800EC2A0_player;

void func_80065D7C(void) {
    if (D_800B03DC() != 0) {
        D_800EC2A0_player.unk124 += D_800EC0DC << 7;
    }
}
