#include "ctx.h"
#include "game.h"

typedef struct Unk8 {
    u8 b[8];
} Unk8;

extern Game D_800EC410_game;
extern Unk8 D_80146760_clearRect;
extern s32 D_80146774_cursor;

extern void Gfx_InitBuffers_8005D00C(void);
extern void func_80028370(s32);
extern void Pad_Update_80013254(s32);
extern void Gfx_SwapBuffers_8005DF78(void);
extern s32 CutsceneViewer_MenuUpdate_80146230(void);
extern void Cd_Manage_800125B8(void);
extern void func_800286EC(s32);
extern void func_8002E540(s32);
extern void func_80028F1C(void *);
extern void func_80028D50(void *);
extern void func_80028CE0(void *);
extern void func_80028870(void *, s32, s32, s32);

s32 CutsceneViewer_Menu_8014607C(void) {
    Unk8 sp10;
    s32 ret;
    s32 idx;
    s32 i;
    DrawBuffer *p;

    sp10 = D_80146760_clearRect;
    Gfx_InitBuffers_8005D00C();
    func_80028370(1);
    func_80028870(&sp10, 0, 0, 0x7F);
    func_800286EC(0);

    D_800EC410_game.db[1].draw.isbg = 1;
    D_800EC410_game.db[0].draw.isbg = 1;
    i = 0;
    p = &D_800EC410_game.db[i];
    p->draw.r0 = 0;
    p->draw.g0 = 0;
    p->draw.b0 = 0x7F;
    i = 1;
    p = &D_800EC410_game.db[i];
    p->draw.r0 = 0;
    p->draw.g0 = 0;
    p->draw.b0 = 0x7F;

    D_800EC410_game.bufIdx = 0;
    D_80146774_cursor = 0;

    while (1) {
        Pad_Update_80013254(0);
        Gfx_SwapBuffers_8005DF78();
        ret = CutsceneViewer_MenuUpdate_80146230();
        if (ret != 0) {
            break;
        }
        func_800286EC(0);
        func_8002E540(0);
        idx = D_800EC410_game.bufIdx;
        D_800EC410_game.frame = D_800EC410_game.frame + 1;
        func_80028F1C(&D_800EC410_game.db[idx].disp);
        func_80028D50(&D_800EC410_game.db[D_800EC410_game.bufIdx]);
        func_80028CE0(&D_800EC410_game.db[D_800EC410_game.bufIdx].ot[0xFFF]);
        Cd_Manage_800125B8();
    }
    if (ret < 0) {
        return -1;
    }
    return 0;
}
