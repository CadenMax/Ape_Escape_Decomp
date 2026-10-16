#include "ctx.h"
#include "roomgrid.h"

extern s32 D_8013C4F8_savedVSyncCallback;
extern s32 D_8013C4FC_savedGeomScreen;
extern s32 D_8013C500_savedDepthCue24;
extern s32 D_8013C504_savedDepthCue28;
extern RoomColour D_8013C508_savedBackColor;
extern RoomColour D_8013C50C_savedFogColor;

extern s32 VSyncCallback(s32);
extern s32 ReadGeomScreen(void);

void Cutscene_SaveRenderState_801365FC(void) {
    RoomGrid *p;

    D_8013C4F8_savedVSyncCallback = VSyncCallback(0);
    D_8013C4FC_savedGeomScreen = ReadGeomScreen();
    p = &D_800EC060_roomGrid;
    D_8013C508_savedBackColor = p->backColour;
    D_8013C50C_savedFogColor = p->fogColour;
    D_8013C500_savedDepthCue24 = p->fogScale;
    D_8013C504_savedDepthCue28 = p->fogStart;
}
