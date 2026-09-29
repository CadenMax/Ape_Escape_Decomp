#include "ctx.h"

typedef struct PadInfo {
    u8 pad[0x158];
    s32 unk158;
    s32 unk15C;
    s32 unk160;
} PadInfo;

extern s16 D_8013C5F0[];
extern PadInfo D_800E53E0;
extern u8 D_8013C5E0[];
extern u8 D_8013C570[];
extern s16 D_8013C5C8;
extern s16 D_8013C5CA;
extern s16 D_8013C5CC;
extern s16 D_8013C5CE;
extern s16 D_8013C5D0;
extern s16 D_8013C5D2;
extern s16 D_8013C560[];
extern s32 D_800E5548;

extern void Sound_PlaySE_800878D0(s32);

s32 func_8013B6E4(void) {
    s32 i;
    s32 m;

    for (i = 0; i < 5; i++) {
        if (D_8013C5F0[i] > 0) {
            D_8013C5F0[i]--;
        } else {
            D_8013C5F0[i] = 0;
        }
    }
    m = D_800E53E0.unk160 & D_800E53E0.unk158;
    if (m & 0x800) {
        Sound_PlaySE_800878D0(2);
        return 1;
    }
    if (m & 0x60) {
        Sound_PlaySE_800878D0(3);
        D_8013C5E0[D_8013C5CA] = D_8013C570[D_8013C5C8 + D_8013C5CE];
        if (++D_8013C5CA >= 5) {
            D_8013C5CA = 4;
        }
        if (D_800E53E0.unk160 & D_800E53E0.unk158 & 0x20) {
            D_8013C5F0[1] = 4;
        } else {
            D_8013C5F0[0] = 4;
        }
    } else if (m & 0x80) {
        Sound_PlaySE_800878D0(1);
        D_8013C5E0[D_8013C5CA] = 0xEF;
        if (--D_8013C5CA < 0) {
            D_8013C5CA = 0;
        }
        D_8013C5F0[4] = 4;
    } else if (m & 0x8) {
        Sound_PlaySE_800878D0(0xB);
        D_8013C5F0[3] = 4;
        switch (D_8013C5CC) {
        case 0:
            D_8013C5CC = 1;
            D_8013C5CE = 0x5A;
            D_8013C5D0 = 0x5A;
            D_8013C5D2 = 0xF;
            D_8013C560[2] = -1;
            D_8013C560[3] = 1;
            D_8013C5C8 = 0;
            break;
        case 1:
            D_8013C5CC = 2;
            D_8013C5CE = 0xB4;
            D_8013C5D0 = 0x2C;
            D_8013C5D2 = 0xB;
            D_8013C560[3] = -1;
            D_8013C560[4] = 1;
            D_8013C5C8 = 0;
            break;
        case 2:
            D_8013C5CC = 0;
            D_8013C5CE = 0;
            D_8013C5D0 = 0x5A;
            D_8013C5D2 = 0xF;
            D_8013C560[4] = -1;
            D_8013C560[2] = 1;
            D_8013C5C8 = 0;
            break;
        case 3:
            D_8013C5CC = 4;
            D_8013C5CE = 0;
            D_8013C560[2] = 1;
            D_8013C560[3] = -1;
            break;
        case 4:
            D_8013C5CC = 3;
            D_8013C5CE = 0x2C;
            D_8013C560[2] = -1;
            D_8013C560[3] = 1;
            break;
        }
    } else if (m & 0x4) {
        Sound_PlaySE_800878D0(0xB);
        D_8013C5F0[2] = 4;
        switch (D_8013C5CC) {
        case 2:
            D_8013C5CC = 1;
            D_8013C5CE = 0x5A;
            D_8013C5D0 = 0x5A;
            D_8013C5D2 = 0xF;
            D_8013C560[4] = -1;
            D_8013C560[3] = 1;
            D_8013C5C8 = 0;
            break;
        case 0:
            D_8013C5CC = 2;
            D_8013C5CE = 0xB4;
            D_8013C5D0 = 0x2C;
            D_8013C5D2 = 0xB;
            D_8013C560[2] = -1;
            D_8013C560[4] = 1;
            D_8013C5C8 = 0;
            break;
        case 1:
            D_8013C5CC = 0;
            D_8013C5CE = 0;
            D_8013C5D0 = 0x5A;
            D_8013C5D2 = 0xF;
            D_8013C560[3] = -1;
            D_8013C560[2] = 1;
            D_8013C5C8 = 0;
            break;
        case 3:
            D_8013C5CC = 4;
            D_8013C5CE = 0;
            D_8013C560[2] = 1;
            D_8013C560[3] = -1;
            break;
        case 4:
            D_8013C5CC = 3;
            D_8013C5CE = 0x2C;
            D_8013C560[2] = -1;
            D_8013C560[3] = 1;
            break;
        }
    }
    if (D_800E5548 == 0x1000) {
        Sound_PlaySE_800878D0(0);
        if ((D_8013C5C8 -= D_8013C5D2) < 0) {
            D_8013C5C8 += D_8013C5D0;
        }
    }
    if (D_800E5548 == 0x4000) {
        Sound_PlaySE_800878D0(0);
        if ((D_8013C5C8 += D_8013C5D2) >= D_8013C5D0) {
            D_8013C5C8 -= D_8013C5D0;
        }
    }
    if (D_800E5548 == 0x2000) {
        Sound_PlaySE_800878D0(0);
        if (++D_8013C5C8 >= D_8013C5D0) {
            D_8013C5C8 = 0;
        }
    }
    if (D_800E5548 == 0x8000) {
        Sound_PlaySE_800878D0(0);
        if (--D_8013C5C8 < 0) {
            D_8013C5C8 = D_8013C5D0 - 1;
        }
    }
    return 0;
}
