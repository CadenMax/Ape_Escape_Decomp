#include "ctx.h"

typedef struct Scratch {
    u8 unk0[0x5E];
    u16 unk5E;
    u8 unk60[0x10];
    s16 unk70 : 16;
} Scratch;

extern s8 D_800EC392_heldGadget;

s32 PlayerCond_NetFlickForward_8006518C(void) {
    s32 ret;
    Scratch *p;

    ret = 0;
    p = (Scratch *)0x1F800000;
    if (p->unk70 >= 0xB51) {
        if (p->unk5E & 0xC) {
            ret = (D_800EC392_heldGadget == 1);
        }
    }
    return ret;
}
