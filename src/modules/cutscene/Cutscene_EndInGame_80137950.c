#include "ctx.h"
#include "roomgrid.h"
#include "roommodel.h"
#include "game.h"

extern RoomModel *D_800B4E24_roomModels;
extern Game D_800EC410_game;
extern s32 D_8013C4FC_savedGeomScreen;
extern void *D_8013C218_ringBuf;
extern s32 D_8013C524_vsyncRate;
extern s32 D_8013C510_inGameSavedDepthCue24;
extern s32 D_8013C514_inGameSavedDepthCue28;

extern void Mem_Sfree_8008C144();
extern void SetGeomScreen(s32);
extern void StUnSetRing(void);
extern s32 CdControl(s32, s32, s32);
extern void Cutscene_FreeObjects_80139E2C(void);
extern void Cutscene_EndRoomFixup_8005BC30(void);
extern void Gfx_InitBuffers_8005D00C(void);
extern void DrawSync(s32);
extern void VSync(s32);
extern void PutDispEnv(void *);
extern void PutDrawEnv(void *);

void Cutscene_EndInGame_80137950(s32 arg0, u8 *savedFlags) {
    s32 i;
    RoomModel *e;
    u32 *p;

    if (savedFlags != 0) {
        i = D_800EC410_game.modelCount - 1;
        if (i >= 0) {
            e = (RoomModel *)((i * sizeof(RoomModel)) + (u32)D_800B4E24_roomModels);
            do {
                p = e->model;
                e--;
                *p = (*p & 0xFFF0FFFF) | (savedFlags[i] << 16);
                i--;
            } while (i >= 0);
        }

        Mem_Sfree_8008C144(savedFlags);
    }

    SetGeomScreen(D_8013C4FC_savedGeomScreen);
    StUnSetRing();

    while (CdControl(9, 0, 0) == 0) {
    }

    Cutscene_FreeObjects_80139E2C();
    Mem_Sfree_8008C144(D_8013C218_ringBuf);
    Cutscene_EndRoomFixup_8005BC30();
    Gfx_InitBuffers_8005D00C();
    DrawSync(0);
    VSync(D_8013C524_vsyncRate);
    PutDispEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx].disp);
    PutDrawEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx].draw);
    D_800EC060_roomGrid.fogScale = D_8013C510_inGameSavedDepthCue24;
    D_800EC060_roomGrid.fogStart = D_8013C514_inGameSavedDepthCue28;
    D_800EC060_roomGrid.modelFarZ = (D_8013C514_inGameSavedDepthCue28 * 4) + 0x400;
}
