#include "ctx.h"

typedef struct Unk4 {
    u8 unk0[4];
} Unk4;

typedef struct Struct800EC060 {
    u8 unk0[0x1C];
    Unk4 unk1C;
    Unk4 unk20;
    s32 unk24;
    s32 unk28;
} Struct800EC060;

extern Struct800EC060 D_800EC060_roomGrid;
extern s32 D_8013C4F8_savedVSyncCallback;
extern s32 D_8013C4FC_savedGeomScreen;
extern s32 D_8013C500_savedDepthCue24;
extern s32 D_8013C504_savedDepthCue28;
extern Unk4 D_8013C508_savedBackColor;
extern Unk4 D_8013C50C;

extern s32 func_8002E7E0(s32);
extern s32 func_800315F0(void);

void Cutscene_SaveRenderState_801365FC(void) {
    Struct800EC060 *p;

    D_8013C4F8_savedVSyncCallback = func_8002E7E0(0);
    D_8013C4FC_savedGeomScreen = func_800315F0();
    p = &D_800EC060_roomGrid;
    D_8013C508_savedBackColor = p->unk20;
    D_8013C50C = p->unk1C;
    D_8013C500_savedDepthCue24 = p->unk24;
    D_8013C504_savedDepthCue28 = p->unk28;
}
