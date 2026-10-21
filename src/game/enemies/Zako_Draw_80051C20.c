#include "ctx.h"
#include "game.h"
#include "zako.h"

typedef struct UnkSub {
    u8 pad0[6];
    u16 vertCount;                      // model header vertex count (rainbow colour count)
} UnkSub;

extern Game D_800EC410_game;
extern s32 D_800E7DC0_projVerts[1];

extern void VectorNormalSS(s32 *, s32 *);
extern s16 Zako_GetGroundY_80056C78(void *, s32, s32, s32);
extern void Shadow_Draw_8001F624(s32 *, s32, s32, s32);
extern void Zako_CalcMatrix_800518CC(Zako *);
extern void Model_PoseBones_800157A0(Zako *, s32);
extern void Zako_UpdateAttachPoints_800516F8(Zako *);
extern void Zako_PlaceRoomObjAtRidePoint_80051760(Zako *);
extern void Model_ProjectVerts_80016A80(Zako *);
extern void Model_RainbowColours_8001D4C8(s32 *, u16);
extern void Model_DrawRainbow_8001D550(s32 *, s32 *, Zako *);
extern void Zako_DrawModel_80051AC4(s32 *, s32 *, Zako *, s32);

void Zako_Draw_80051C20(Zako *z) {
    s32 tint;
    s32 phase;
    u8 flash;

    VectorNormalSS((s32 *)&z->dir, (s32 *)&z->dir);

    if (z->shadowSize > 0) {
        Shadow_Draw_8001F624(&z->posX, Zako_GetGroundY_80056C78(z, 0, 0, 0), z->shadowSize, z->groundTilt);
    }

    Zako_CalcMatrix_800518CC(z);
    Model_PoseBones_800157A0(z, 3);

    if ((z->flags.w >> 0xD) & 1) {
        Zako_UpdateAttachPoints_800516F8(z);
    }

    if (z->roomObj != 0xFFFF) {
        Zako_PlaceRoomObjAtRidePoint_80051760(z);
    }

    Model_ProjectVerts_80016A80(z);

    if ((z->flags.w >> 0x1A) & 1) {
        Model_RainbowColours_8001D4C8(D_800E7DC0_projVerts, ((UnkSub *)z->model)->vertCount);
        Model_DrawRainbow_8001D550((s32 *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot, D_800E7DC0_projVerts, z);
        return;
    }

    flash = z->hitFlash;
    if (flash != 0) {
        phase = D_800EC410_game.frame % 5;
        if (phase >= 3) {
            phase = 5 - phase;
        }

        tint = (phase * 255) / 2;
        z->hitFlash = flash - 1;
    } else {
        tint = 0;
    }

    Zako_DrawModel_80051AC4((s32 *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot, D_800E7DC0_projVerts, z, tint);
}
