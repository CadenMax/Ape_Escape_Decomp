#include "ctx.h"
#include "game.h"
#include "gadget.h"

typedef struct EC120 {
    u8 pad0[0x9C];
    u8 *unk9C;
} EC120;

extern Game D_800EC410_game;
extern Gadgets D_800F51E0_gadgets;
extern u16 D_800EC2FE_playerState;
extern s16 D_800E5594_padRightSpin;
extern EC120 D_800EC120_gadgetModels;
extern u8 D_800E9F00_gadgetBoneMat[];
extern MATRIX D_800F49D0_gadgetPoseMat;

extern void StunClub_DrawModel_8009ACD4(void *, MATRIX *, s32);
extern void func_8002FB20(MATRIX *);
extern void func_8002FB50(MATRIX *);
extern void func_80031250(void *, SVECTOR *, SVECTOR *);
extern void Sound_StopSE_80088144(s32, s16);
extern s16 Sound_PlayLooped_800879B8(s32, s32);
extern void Trail_Push_8001F8D0(void);
extern void Trail_Draw_8001F974(void);

void StunClub_Update_8009A8E0(void) {
    SVECTOR sv;
    SVECTOR *pv;
    Gadgets *f;
    s32 v;
    s32 z;
    s32 k;

    if (D_800EC410_game.freezeFlags & 1) {
        StunClub_DrawModel_8009ACD4(D_800E9F00_gadgetBoneMat, &D_800F49D0_gadgetPoseMat, D_800F51E0_gadgets.u.stunClub.angle + 0x800);
        return;
    }
    v = D_800EC2FE_playerState;
    if (v < 0x8C) {
        if (v >= 0x8A && D_800F51E0_gadgets.u.stunClub.angle < 0x2000) {
            D_800F51E0_gadgets.u.stunClub.accel = -0x40;
            D_800F51E0_gadgets.u.stunClub.speed += abs(D_800E5594_padRightSpin) * 4;
        }
    }
    D_800F51E0_gadgets.u.stunClub.angle += D_800F51E0_gadgets.u.stunClub.speed;
    D_800F51E0_gadgets.u.stunClub.speed += D_800F51E0_gadgets.u.stunClub.accel;
    if (D_800F51E0_gadgets.u.stunClub.angle < 0) {
        D_800F51E0_gadgets.u.stunClub.angle = 0;
        D_800F51E0_gadgets.u.stunClub.speed = 0;
        D_800F51E0_gadgets.u.stunClub.accel = 0;
    }
    k = D_800F51E0_gadgets.u.stunClub.spinHold;
    if (k > 0) {
        if (k > 5) {
            k = 5;
        }
        D_800F51E0_gadgets.u.stunClub.spinHold = k - 1;
    }
    f = &D_800F51E0_gadgets;
    z = f->u.stunClub.angle;
    if (z > 0x800) {
        z = 0x800;
    }
    StunClub_DrawModel_8009ACD4(D_800E9F00_gadgetBoneMat, &D_800F49D0_gadgetPoseMat, z + 0x800);
    func_8002FB20(&f->u.stunClub.mat);
    func_8002FB50(&f->u.stunClub.mat);
    func_80031250(D_800EC120_gadgetModels.unk9C + 0x40, &f->u.stunClub.base, pv = &sv);
    func_80031250(D_800EC120_gadgetModels.unk9C + 0x48, &f->u.stunClub.tip, pv);
    v = D_800EC2FE_playerState;
    if (v < 0x8E) {
        if (v >= 0x8A) {
            if (f->u.stunClub.voice == -1) {
                f->u.stunClub.voice = Sound_PlayLooped_800879B8(0, 0x3D);
            }
            Trail_Push_8001F8D0();
            goto end;
        }
    }
    if (D_800F51E0_gadgets.u.stunClub.voice != -1) {
        Sound_StopSE_80088144(0x3D, D_800F51E0_gadgets.u.stunClub.voice);
        D_800F51E0_gadgets.u.stunClub.voice = -1;
    }
end:
    Trail_Draw_8001F974();
}

void func_8009AB08(void) {
    SVECTOR sv;
    SVECTOR *pv;
    Gadgets *f;
    s32 v;
    s32 k;

    if (D_800EC410_game.freezeFlags & 1) {
        StunClub_DrawModel_8009ACD4(D_800E9F00_gadgetBoneMat, &D_800F49D0_gadgetPoseMat, D_800F51E0_gadgets.u.stunClub.angle + 0x800);
        return;
    }
    v = D_800EC2FE_playerState;
    if (v < 0x8C) {
        if (v >= 0x8A && D_800F51E0_gadgets.u.stunClub.angle < 0x2000) {
            D_800F51E0_gadgets.u.stunClub.accel = -0x40;
            D_800F51E0_gadgets.u.stunClub.speed += abs(D_800E5594_padRightSpin) * 4;
        }
    }
    D_800F51E0_gadgets.u.stunClub.angle += D_800F51E0_gadgets.u.stunClub.speed;
    D_800F51E0_gadgets.u.stunClub.speed += D_800F51E0_gadgets.u.stunClub.accel;
    if (D_800F51E0_gadgets.u.stunClub.angle < 0) {
        D_800F51E0_gadgets.u.stunClub.angle = 0;
        D_800F51E0_gadgets.u.stunClub.speed = 0;
        D_800F51E0_gadgets.u.stunClub.accel = 0;
    } else if (D_800F51E0_gadgets.u.stunClub.angle > 0x960) {
        D_800F51E0_gadgets.u.stunClub.angle = 0x960;
        D_800F51E0_gadgets.u.stunClub.speed = 0;
    }
    k = D_800F51E0_gadgets.u.stunClub.spinHold;
    if (k > 0) {
        if (k > 5) {
            k = 5;
        }
        D_800F51E0_gadgets.u.stunClub.spinHold = k - 1;
    }
    StunClub_DrawModel_8009ACD4(D_800E9F00_gadgetBoneMat, &D_800F49D0_gadgetPoseMat, D_800F51E0_gadgets.u.stunClub.angle + 0x800);
    f = &D_800F51E0_gadgets;
    func_8002FB20(&f->u.stunClub.mat);
    func_8002FB50(&f->u.stunClub.mat);
    func_80031250(D_800EC120_gadgetModels.unk9C + 0x40, &f->u.stunClub.base, pv = &sv);
    func_80031250(D_800EC120_gadgetModels.unk9C + 0x48, &f->u.stunClub.tip, pv);
    Trail_Draw_8001F974();
}
