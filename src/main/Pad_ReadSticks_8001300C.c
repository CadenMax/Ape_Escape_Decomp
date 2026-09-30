#include "ctx.h"
#include "pad.h"

typedef struct {
    /* 0x0 */ u8 unk0;
    /* 0x1 */ u8 unk1;
    /* 0x2 */ u8 unk2[2];
    /* 0x4 */ u8 unk4;
    /* 0x5 */ u8 unk5;
    /* 0x6 */ u8 unk6;
    /* 0x7 */ u8 unk7;
} Unk800E5390;

extern Pad D_800E53E0_pad;
extern Unk800E5390 D_800E5390_padBufs;
extern s32 D_800A8B38_demoPlaying;

void Pad_ReadSticks_8001300C(void) {
    u32 idx;
    u8 *p;

    idx = (D_800E53E0_pad.head + 1) % 40;
    p = D_800E53E0_pad.samples[idx].ub;
    if (D_800A8B38_demoPlaying == 0) {
        if (D_800E5390_padBufs.unk1 != 0x73) {
            D_800E5390_padBufs.unk4 = 0x80;
            D_800E5390_padBufs.unk5 = 0x80;
            D_800E5390_padBufs.unk6 = 0x80;
            D_800E5390_padBufs.unk7 = 0x80;
        }
        p[0] = D_800E5390_padBufs.unk4 + 0x80;
        p[1] = 0x7F - D_800E5390_padBufs.unk5;
        p[2] = D_800E5390_padBufs.unk6 + 0x80;
        p[3] = 0x7F - D_800E5390_padBufs.unk7;
        D_800E53E0_pad.rightGesture[idx] = 0;
        D_800E53E0_pad.head = idx;
    }
}
