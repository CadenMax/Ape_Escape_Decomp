#include "ctx.h"

typedef struct Unk800EC2A0 {
    char pad0[0xE8];
    s16 unkE8;
} Unk800EC2A0;

extern Unk800EC2A0 D_800EC2A0_player;
extern void func_8005E45C(s32);

void func_8005E7C4(s32 arg0) {
    s32 temp;

    temp = D_800EC2A0_player.unkE8 + arg0;
    func_8005E45C(1);
    if (temp < 6) {
        D_800EC2A0_player.unkE8 = temp;
        return;
    }
    D_800EC2A0_player.unkE8 = 5;
}
