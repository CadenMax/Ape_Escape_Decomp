#include "ctx.h"
#include "game.h"

typedef struct F51E0 {
    u8 pad0[4];
    MATRIX unk4;
    s32 pad24;
    s16 unk28;
    s16 unk2A;
    s16 unk2C;
    s16 pad2E;
    u8 pad30[4];
    SVECTOR unk34;
    SVECTOR unk3C;
    s16 unk44;
    s16 pad46;
    s16 unk48;
} F51E0;

typedef struct EC120 {
    u8 pad0[0x9C];
    u8 *unk9C;
} EC120;

extern Game D_800EC410_game;
extern F51E0 D_800F51E0_gadgets;
extern u16 D_800EC2FE_playerState;
extern s16 D_800E5594_padRightSpin;
extern EC120 D_800EC120_gadgetModels;
extern u8 D_800E9F00[];
extern MATRIX D_800F49D0;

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
    F51E0 *f;
    s32 v;
    s32 z;
    s32 k;

    if (D_800EC410_game.freezeFlags & 1) {
        StunClub_DrawModel_8009ACD4(D_800E9F00, &D_800F49D0, D_800F51E0_gadgets.unk28 + 0x800);
        return;
    }
    v = D_800EC2FE_playerState;
    if (v < 0x8C) {
        if (v >= 0x8A && D_800F51E0_gadgets.unk28 < 0x2000) {
            D_800F51E0_gadgets.unk2C = -0x40;
            D_800F51E0_gadgets.unk2A += abs(D_800E5594_padRightSpin) * 4;
        }
    }
    D_800F51E0_gadgets.unk28 += D_800F51E0_gadgets.unk2A;
    D_800F51E0_gadgets.unk2A += D_800F51E0_gadgets.unk2C;
    if (D_800F51E0_gadgets.unk28 < 0) {
        D_800F51E0_gadgets.unk28 = 0;
        D_800F51E0_gadgets.unk2A = 0;
        D_800F51E0_gadgets.unk2C = 0;
    }
    k = D_800F51E0_gadgets.unk44;
    if (k > 0) {
        if (k > 5) {
            k = 5;
        }
        D_800F51E0_gadgets.unk44 = k - 1;
    }
    f = &D_800F51E0_gadgets;
    z = f->unk28;
    if (z > 0x800) {
        z = 0x800;
    }
    StunClub_DrawModel_8009ACD4(D_800E9F00, &D_800F49D0, z + 0x800);
    func_8002FB20(&f->unk4);
    func_8002FB50(&f->unk4);
    func_80031250(D_800EC120_gadgetModels.unk9C + 0x40, &f->unk34, pv = &sv);
    func_80031250(D_800EC120_gadgetModels.unk9C + 0x48, &f->unk3C, pv);
    v = D_800EC2FE_playerState;
    if (v < 0x8E) {
        if (v >= 0x8A) {
            if (f->unk48 == -1) {
                f->unk48 = Sound_PlayLooped_800879B8(0, 0x3D);
            }
            Trail_Push_8001F8D0();
            goto end;
        }
    }
    if (D_800F51E0_gadgets.unk48 != -1) {
        Sound_StopSE_80088144(0x3D, D_800F51E0_gadgets.unk48);
        D_800F51E0_gadgets.unk48 = -1;
    }
end:
    Trail_Draw_8001F974();
}

void func_8009AB08(void) {
    SVECTOR sv;
    SVECTOR *pv;
    F51E0 *f;
    s32 v;
    s32 k;

    if (D_800EC410_game.freezeFlags & 1) {
        StunClub_DrawModel_8009ACD4(D_800E9F00, &D_800F49D0, D_800F51E0_gadgets.unk28 + 0x800);
        return;
    }
    v = D_800EC2FE_playerState;
    if (v < 0x8C) {
        if (v >= 0x8A && D_800F51E0_gadgets.unk28 < 0x2000) {
            D_800F51E0_gadgets.unk2C = -0x40;
            D_800F51E0_gadgets.unk2A += abs(D_800E5594_padRightSpin) * 4;
        }
    }
    D_800F51E0_gadgets.unk28 += D_800F51E0_gadgets.unk2A;
    D_800F51E0_gadgets.unk2A += D_800F51E0_gadgets.unk2C;
    if (D_800F51E0_gadgets.unk28 < 0) {
        D_800F51E0_gadgets.unk28 = 0;
        D_800F51E0_gadgets.unk2A = 0;
        D_800F51E0_gadgets.unk2C = 0;
    } else if (D_800F51E0_gadgets.unk28 > 0x960) {
        D_800F51E0_gadgets.unk28 = 0x960;
        D_800F51E0_gadgets.unk2A = 0;
    }
    k = D_800F51E0_gadgets.unk44;
    if (k > 0) {
        if (k > 5) {
            k = 5;
        }
        D_800F51E0_gadgets.unk44 = k - 1;
    }
    StunClub_DrawModel_8009ACD4(D_800E9F00, &D_800F49D0, D_800F51E0_gadgets.unk28 + 0x800);
    f = &D_800F51E0_gadgets;
    func_8002FB20(&f->unk4);
    func_8002FB50(&f->unk4);
    func_80031250(D_800EC120_gadgetModels.unk9C + 0x40, &f->unk34, pv = &sv);
    func_80031250(D_800EC120_gadgetModels.unk9C + 0x48, &f->unk3C, pv);
    Trail_Draw_8001F974();
}
