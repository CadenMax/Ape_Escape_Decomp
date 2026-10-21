#include "ctx.h"
#include "cutscene.h"
#include "roomgrid.h"
#include "game.h"

extern Game D_800EC410_game;
extern CdlLOC D_8013C1C0_end3StrPos;
extern void *D_8013C218_ringBuf;
extern s32 D_8013C4F8_savedVSyncCallback;
extern s32 D_8013C4FC_savedGeomScreen;
extern s32 D_8013C500_savedDepthCue24;
extern s32 D_8013C504_savedDepthCue28;
extern RoomColour D_8013C508_savedBackColor;
extern RoomColour D_8013C50C_savedFogColor;

extern void StUnSetRing(void);
extern s32 CdPosToInt(CdlLOC *);
extern void CdIntToPos(s32, CdlLOC *);
extern void Cutscene_PlayXAUntilButton_801364A8(CdlLOC *, CdlLOC *, s32, s32);
extern void Sound_SetCDVolume_80086320(s32);
extern void Cutscene_SetXAChannel_80136ED0(s32);
extern s32 CdControl(s32, s32, s32);
extern void Cutscene_FadeOut_80137050(s32);
extern void Cutscene_FreeObjects_80139E2C(void);
extern void Mem_Sfree_8008C144(void *);
extern void VSyncCallback(s32);
extern void SetGeomScreen(s32);
extern void Cutscene_RestoreTextClut_8013AAE0(void);
extern void Cutscene_SaveRestoreVram_8013BAF0(s32);
extern void DrawSync(s32);

void Cutscene_EndScene_80136A38(s32 arg0) {
    CdlLOC a;
    CdlLOC b;
    s32 base;
    RoomGrid *p;

    StUnSetRing();

    if (D_800EC410_game.cutscene == 6 && arg0 == 0) {
        base = CdPosToInt(&D_8013C1C0_end3StrPos);
        a.minute = 0;
        a.second = 0x25;
        a.sector = 0x33;
        CdIntToPos(base + CdPosToInt(&a), &a);
        b.minute = 2;
        b.second = 0x42;
        b.sector = 0x33;
        CdIntToPos(base + CdPosToInt(&b), &b);
        Cutscene_PlayXAUntilButton_801364A8(&a, &b, 1, 0);
    }

    Sound_SetCDVolume_80086320(2);
    Cutscene_SetXAChannel_80136ED0(0);

    while (CdControl(9, 0, 0) == 0) {
    }

    Cutscene_SetXAChannel_80136ED0(0);

    while (CdControl(9, 0, 0) == 0) {
    }

    Cutscene_FadeOut_80137050(arg0);
    Cutscene_FreeObjects_80139E2C();
    Mem_Sfree_8008C144(D_8013C218_ringBuf);
    D_8013C218_ringBuf = 0;
    VSyncCallback(D_8013C4F8_savedVSyncCallback);
    SetGeomScreen(D_8013C4FC_savedGeomScreen);
    D_800EC410_game.db[0].primBase = (void *)0x801A8000; // DrawBuffer.primBase, each buffer's packet-area base (Cutscene_InitDisplay set 0x801C6000 / 0x801DF000; main's Gfx_InitBuffers uses 0x801A8000 / 0x801D0000)
    D_800EC410_game.db[1].primBase = (void *)0x801C1000;
    p = &D_800EC060_roomGrid;
    p->fogScale = D_8013C500_savedDepthCue24;
    p->fogStart = D_8013C504_savedDepthCue28;
    p->backColour = D_8013C508_savedBackColor;
    p->fogColour = D_8013C50C_savedFogColor;
    Cutscene_RestoreTextClut_8013AAE0();
    Cutscene_SaveRestoreVram_8013BAF0(1);
    DrawSync(0);
}
