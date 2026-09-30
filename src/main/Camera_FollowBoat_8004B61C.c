#include "ctx.h"
#include "player.h"
#include "pad.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    s32 pad18[23];
    s32 unk74;
} Scratch;

typedef struct {
    s32 pad0[14];
    s32 unk38;
    s32 unk3C;
    s32 unk40;
} Unk8004B61C;

extern Player D_800EC2A0_player;
extern s32 D_800E5538_padHeld;
extern Pad D_800E53E0_pad;

extern s32 Camera_FocusFacing_80047380(void *arg0);
extern s32 func_8002FC40(s32);
extern s32 func_8002FB70(s32);
extern void Camera_EaseAt_80047578(void *, s32, s32, s32);
extern void Camera_EaseEye_80047484(void *, s32, s32, s32);

// // Follow camera while Spike rides the boat (playerMode 3, kind-2 stage object): orbits him at dist -> 0x464, d-pad left/right or his facing turn it, up/down raise/lower; eases with Camera_EaseAt(8,8,8) / Camera_EaseEye(5,8,5)
void Camera_FollowBoat_8004B61C(Unk8004B61C *arg0) {
    Scratch *sp = (Scratch *)0x1F800000;

    sp->unk10 = D_800EC2A0_player.posX;
    sp->unk12 = D_800EC2A0_player.posY - 0x80;
    sp->unk14 = D_800EC2A0_player.posZ;
    arg0->unk38 = (arg0->unk38 + 0x464) / 2;
    Camera_FocusFacing_80047380(arg0);
    if ((D_800E5538_padHeld & 0xA000) == 0) {
        if (sp->unk74 < -0xB6) {
            arg0->unk40 = (arg0->unk40 + 0x1016) % 0x1000;
        } else if (sp->unk74 >= 0xB7) {
            arg0->unk40 = (arg0->unk40 + 0xFEA) % 0x1000;
        }
    } else {
        if (D_800E5538_padHeld & 0x8000) {
            arg0->unk40 = (arg0->unk40 + 0xFC8) % 0x1000;
        }
        if (D_800E5538_padHeld & 0x2000) {
            arg0->unk40 = (arg0->unk40 + 0x1038) % 0x1000;
        }
    }
    sp->unk8 = sp->unk10;
    sp->unkA = sp->unk12;
    sp->unkC = sp->unk14;
    sp->unk0 = sp->unk10 + ((func_8002FC40(arg0->unk40) * arg0->unk38) >> 12);
    sp->unk2 = sp->unk12 - 0x1E0;
    sp->unk4 = sp->unk14 + ((func_8002FB70(arg0->unk40) * arg0->unk38) >> 12);
    if (D_800E53E0_pad.held & 0x4000) {
        sp->unk2 += 0x180;
    }
    if (D_800E53E0_pad.held & 0x1000) {
        sp->unk2 -= 0x200;
        sp->unkA += 0x100;
    }
    Camera_EaseAt_80047578(arg0, 8, 8, 8);
    Camera_EaseEye_80047484(arg0, 5, 8, 5);
}
