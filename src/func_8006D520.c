#include "ctx.h"

typedef struct Unk800BAE60 {
    u8 unk0[6];
    u8 unk6;
    u8 unk7;
} Unk800BAE60;

extern Unk800BAE60 D_800BAE60[32];
extern u8 D_800B1C20;

void func_8006D520(Unk800BAE60 *arg0, s32 arg1) {
    *(D_800B1C20 + D_800BAE60) = *arg0;
    (D_800B1C20 + D_800BAE60)->unk6 = 9;
    (D_800B1C20 + D_800BAE60)->unk7 = arg1;
    D_800B1C20 = (D_800B1C20 + 1) % 32;
}
