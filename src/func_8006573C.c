#include "ctx.h"

typedef struct Scratch {
    u8 pad0[0x54];
    s32 unk54;
    s32 unk58;
} Scratch;

#define SCRATCH ((Scratch *)0x1F800000)

extern s32 D_800EC2D4;
extern void func_8006C5EC(void);

s32 func_8006573C(void) {
    s32 temp;

    if (((SCRATCH->unk54 & SCRATCH->unk58) & 0xA) != 0) {
        temp = D_800EC2D4;
        if (temp < 0) {
            temp = -temp;
        }
        if (temp < 0x26) {
            func_8006C5EC();
            return 1;
        }
        return 0;
    }
    return 0;
}
