#include "ctx.h"
#include "roommodel.h"
#include "game.h"

typedef struct Unk800EC060 {
    s32 unk00[9];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
} Unk800EC060;

extern RoomModel *D_800B4E24_roomModels;
extern Game D_800EC410_game;
extern Unk800EC060 D_800EC060_roomGrid;
extern s32 D_8013C4FC_savedGeomScreen;
extern s32 D_8013C218_ringBuf;
extern s32 D_8013C524_vsyncRate;
extern s32 D_8013C510_inGameSavedDepthCue24;
extern s32 D_8013C514_inGameSavedDepthCue28;

extern void Mem_Sfree_8008C144();
extern void func_8002FB10(s32);
extern void func_80026A70(void);
extern s32 func_800240AC(s32, s32, s32);
extern void Cutscene_FreeObjects_80139E2C(void);
extern void Cutscene_EndRoomFixup_8005BC30(void);
extern void Gfx_InitBuffers_8005D00C(void);
extern void func_800286EC(s32);
extern void func_8002E540(s32);
extern void func_80028F1C(void *);
extern void func_80028D50(void *);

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
    func_8002FB10(D_8013C4FC_savedGeomScreen);
    func_80026A70();
    while (func_800240AC(9, 0, 0) == 0) {
    }
    Cutscene_FreeObjects_80139E2C();
    Mem_Sfree_8008C144(D_8013C218_ringBuf);
    Cutscene_EndRoomFixup_8005BC30();
    Gfx_InitBuffers_8005D00C();
    func_800286EC(0);
    func_8002E540(D_8013C524_vsyncRate);
    func_80028F1C(&D_800EC410_game.db[D_800EC410_game.bufIdx].disp);
    func_80028D50(&D_800EC410_game.db[D_800EC410_game.bufIdx].draw);
    D_800EC060_roomGrid.unk24 = D_8013C510_inGameSavedDepthCue24;
    D_800EC060_roomGrid.unk28 = D_8013C514_inGameSavedDepthCue28;
    D_800EC060_roomGrid.unk2C = (D_8013C514_inGameSavedDepthCue28 * 4) + 0x400;
}
