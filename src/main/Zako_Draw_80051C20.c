#include "ctx.h"
#include "game.h"
#include "zako.h"

typedef struct UnkSub {
    u8 pad0[6];
    u16 unk6;
} UnkSub;

extern Game D_800EC410_game;
extern s32 D_800E7DC0_projVerts[1];

extern void func_80030200(s32 *, s32 *);
extern s16 Zako_GetGroundY_80056C78(void *, s32, s32, s32);
extern void Shadow_Draw_8001F624(s32 *, s32, s32, s32);
extern void Zako_CalcMatrix_800518CC(Zako *);
extern void Model_PoseBones_800157A0(Zako *, s32);
extern void Zako_UpdateAttachPoints_800516F8(Zako *);
extern void Zako_UpdateRoomObj_80051760(Zako *);
extern void Model_ProjectVerts_80016A80(Zako *);
extern void Model_RainbowColours_8001D4C8(s32 *, u16);
extern void Model_DrawRainbow_8001D550(s32 *, s32 *, Zako *);
extern void Zako_DrawModel_80051AC4(s32 *, s32 *, Zako *, s32);

void Zako_Draw_80051C20(Zako *arg0) {
    s32 var_a3;
    s32 t;
    u8 temp;

    func_80030200((s32 *)&arg0->dir, (s32 *)&arg0->dir);
    if (arg0->shadowSize > 0) {
        Shadow_Draw_8001F624(&arg0->posX, Zako_GetGroundY_80056C78(arg0, 0, 0, 0), arg0->shadowSize, arg0->groundTilt);
    }
    Zako_CalcMatrix_800518CC(arg0);
    Model_PoseBones_800157A0(arg0, 3);
    if ((arg0->flags.w >> 0xD) & 1) {
        Zako_UpdateAttachPoints_800516F8(arg0);
    }
    if (arg0->roomObj != 0xFFFF) {
        Zako_UpdateRoomObj_80051760(arg0);
    }
    Model_ProjectVerts_80016A80(arg0);
    if ((arg0->flags.w >> 0x1A) & 1) {
        Model_RainbowColours_8001D4C8(D_800E7DC0_projVerts, ((UnkSub *)arg0->model)->unk6);
        Model_DrawRainbow_8001D550((s32 *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot, D_800E7DC0_projVerts, arg0);
        return;
    }
    temp = arg0->hitFlash;
    if (temp != 0) {
        t = D_800EC410_game.frame % 5;
        if (t >= 3) {
            t = 5 - t;
        }
        var_a3 = (t * 255) / 2;
        arg0->hitFlash = temp - 1;
    } else {
        var_a3 = 0;
    }
    Zako_DrawModel_80051AC4((s32 *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot, D_800E7DC0_projVerts, arg0, var_a3);
}
