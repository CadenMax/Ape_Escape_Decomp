#include "ctx.h"

typedef struct {
    s16 x;
    s16 y;
    s16 tx;
    s16 ty;
    u32 uvclut;                         // the label sprite's u0/v0/clut word
} Unk800B2724;

extern Unk800B2724 D_800B2724_pauseLabels[];

void Pause_SetLabelLayout_80081C30(s32 layout) {
    switch (layout) {
    case 0:
        D_800B2724_pauseLabels[0].tx = 0x80;
        D_800B2724_pauseLabels[0].ty = -0x20;
        D_800B2724_pauseLabels[1].tx = -0x80;
        D_800B2724_pauseLabels[1].ty = 0x6E;
        D_800B2724_pauseLabels[2].tx = 0x200;
        D_800B2724_pauseLabels[2].ty = 0x6E;
        D_800B2724_pauseLabels[3].tx = 0x80;
        D_800B2724_pauseLabels[3].ty = 0x120;
        break;
    case 1:
        D_800B2724_pauseLabels[0].x = 0x80;
        D_800B2724_pauseLabels[0].y = 0x3C;
        D_800B2724_pauseLabels[1].x = 0x28;
        D_800B2724_pauseLabels[1].y = 0x76;
        D_800B2724_pauseLabels[2].x = 0xDC;
        D_800B2724_pauseLabels[2].y = 0x76;
        D_800B2724_pauseLabels[3].x = 0x80;
        D_800B2724_pauseLabels[3].y = 0xB2;
        break;
    case 2:
        D_800B2724_pauseLabels[0].x = 0x78;
        D_800B2724_pauseLabels[0].y = 0x1E;
        D_800B2724_pauseLabels[1].x = -0x80;
        D_800B2724_pauseLabels[1].y = 0x6E;
        D_800B2724_pauseLabels[2].x = 0x200;
        D_800B2724_pauseLabels[2].y = 0x6E;
        D_800B2724_pauseLabels[3].x = 0x80;
        D_800B2724_pauseLabels[3].y = 0x120;
        break;
    case 3:
        D_800B2724_pauseLabels[0].x = 0x80;
        D_800B2724_pauseLabels[0].y = -0x20;
        D_800B2724_pauseLabels[1].x = -0x80;
        D_800B2724_pauseLabels[1].y = 0x6E;
        D_800B2724_pauseLabels[2].x = 0x78;
        D_800B2724_pauseLabels[2].y = 0x1E;
        D_800B2724_pauseLabels[3].x = 0x80;
        D_800B2724_pauseLabels[3].y = 0x120;
        break;
    case 4:
        D_800B2724_pauseLabels[0].x = 0x80;
        D_800B2724_pauseLabels[0].y = -0x20;
        D_800B2724_pauseLabels[1].x = 0x78;
        D_800B2724_pauseLabels[1].y = 0x1E;
        D_800B2724_pauseLabels[2].x = 0x200;
        D_800B2724_pauseLabels[2].y = 0x6E;
        D_800B2724_pauseLabels[3].x = 0x80;
        D_800B2724_pauseLabels[3].y = 0x120;
        break;
    case 5:
        D_800B2724_pauseLabels[0].x = 0x80;
        D_800B2724_pauseLabels[0].y = -0x20;
        D_800B2724_pauseLabels[1].x = -0x80;
        D_800B2724_pauseLabels[1].y = 0x6E;
        D_800B2724_pauseLabels[2].x = 0x200;
        D_800B2724_pauseLabels[2].y = 0x6E;
        D_800B2724_pauseLabels[3].x = 0x78;
        D_800B2724_pauseLabels[3].y = 0x1E;
        break;
    }
}
