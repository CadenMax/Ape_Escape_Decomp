#include "ctx.h"

typedef struct {
    u8 pad0[0x1AA];
    u16 unk1AA;
} SpuRegs;

typedef struct SndCtrl {
    u8 pad0[0x1C];
    u16 unk1C;
    u8 pad1E[0x34 - 0x1E];
    u8 unk34;
    u8 unk35;
} SndCtrl;

extern SpuRegs *D_800E1934;
extern SndCtrl D_800F7680;
extern u32 D_800E1840[][3];
extern void (*D_800B4EAC)(void);
extern void func_8002E7B0(s32, void *);
extern s16 func_800A132C(u8, u32, u32, u32);

void func_800A07BC(void *arg0) {
    func_8002E7B0(4, arg0);
}

void func_800A07E0(void) {
    SndCtrl *ctrl;
    u16 i;
    u16 j;

    D_800E1934->unk1AA &= 0xFFCF;
    ctrl = &D_800F7680;
    ctrl->unk1C = 0;
loop:
    if (ctrl->unk35 != 0) {
        if ((D_800E1840[0][1] & 0x7FFFFFFF) == 0) {
            for (i = 0; i < ctrl->unk35 - 1; i++) {
                for (j = 0; j < 3; j++) {
                    D_800E1840[i][j] = D_800E1840[i + 1][j];
                }
            }
            ctrl->unk35--;
            goto loop;
        }
        if ((s32)D_800E1840[0][1] < 0) {
            func_800A132C(1, D_800E1840[0][0], D_800E1840[0][1] & 0x7FFFFFFF, D_800E1840[0][2]);
        } else {
            func_800A132C(0, D_800E1840[0][0], D_800E1840[0][1], D_800E1840[0][2]);
        }
        for (i = 0; i < ctrl->unk35 - 1; i++) {
            for (j = 0; j < 3; j++) {
                D_800E1840[i][j] = D_800E1840[i + 1][j];
            }
        }
        ctrl->unk35--;
        return;
    }
    if (ctrl->unk34 != 0) {
        D_800B4EAC();
    }
}
