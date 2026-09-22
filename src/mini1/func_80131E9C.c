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

extern SpuRegs *D_8017EBB4;
extern SndCtrl D_801806C0;
extern u32 D_8017EAC0[][3];
extern void (*D_801806B8)(void);
extern void func_8012C778(s32, void *);
extern s16 func_801329F8(u8, u32, u32, u32);

void func_80131E9C(void *arg0) {
    func_8012C778(4, arg0);
}

void func_80131EC0(void) {
    SndCtrl *ctrl;
    u8 i;
    u8 j;

    D_8017EBB4->unk1AA &= 0xFFCF;
    ctrl = &D_801806C0;
    ctrl->unk1C = 0;
loop:
    if (ctrl->unk35 != 0) {
        if ((D_8017EAC0[0][1] & 0x7FFFFFFF) == 0) {
            for (i = 0; i < ctrl->unk35 - 1; i++) {
                for (j = 0; j < 3; j++) {
                    D_8017EAC0[i][j] = D_8017EAC0[i + 1][j];
                }
            }
            ctrl->unk35--;
            goto loop;
        }
        if ((s32)D_8017EAC0[0][1] < 0) {
            func_801329F8(1, D_8017EAC0[0][0], D_8017EAC0[0][1] & 0x7FFFFFFF, D_8017EAC0[0][2]);
        } else {
            func_801329F8(0, D_8017EAC0[0][0], D_8017EAC0[0][1], D_8017EAC0[0][2]);
        }
        for (i = 0; i < ctrl->unk35 - 1; i++) {
            for (j = 0; j < 3; j++) {
                D_8017EAC0[i][j] = D_8017EAC0[i + 1][j];
            }
        }
        ctrl->unk35--;
        return;
    }
    if (ctrl->unk34 != 0) {
        D_801806B8();
    }
}
