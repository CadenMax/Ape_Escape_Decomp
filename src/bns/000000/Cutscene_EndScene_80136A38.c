#include "ctx.h"
#include "game.h"

typedef struct {
    u8 minute;
    u8 second;
    u8 sector;
    u8 track;
} CdlLOC;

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

extern Game D_800EC410_game;
extern Struct800EC060 D_800EC060_roomGrid;
extern CdlLOC D_8013C1C0_end3StrPos;
extern s32 D_8013C218_ringBuf;
extern s32 D_8013C4F8_savedVSyncCallback;
extern s32 D_8013C4FC_savedGeomScreen;
extern s32 D_8013C500_savedDepthCue24;
extern s32 D_8013C504_savedDepthCue28;
extern Unk4 D_8013C508_savedBackColor;
extern Unk4 D_8013C50C;

extern void func_80026A70(void);
extern s32 func_80025D84(CdlLOC *);
extern void func_80025C80(s32, CdlLOC *);
extern void Cutscene_PlayXAUntilButton_801364A8(CdlLOC *, CdlLOC *, s32, s32);
extern void Sound_SetCDVolume_80086320(s32);
extern void Cutscene_SetXAChannel_80136ED0(s32);
extern s32 func_800240AC(s32, s32, s32);
extern void Cutscene_FadeOut_80137050(s32);
extern void Cutscene_FreeObjects_80139E2C(void);
extern void Mem_Sfree_8008C144(s32);
extern void func_8002E7E0(s32);
extern void func_8002FB10(s32);
extern void Cutscene_RestoreTextClut_8013AAE0(void);
extern void Cutscene_SaveVram_8013BAF0(s32);
extern void func_800286EC(s32);

void Cutscene_EndScene_80136A38(s32 arg0) {
    CdlLOC a;
    CdlLOC b;
    s32 base;
    Struct800EC060 *p;

    func_80026A70();
    if (D_800EC410_game.cutscene == 6 && arg0 == 0) {
        base = func_80025D84(&D_8013C1C0_end3StrPos);
        a.minute = 0;
        a.second = 0x25;
        a.sector = 0x33;
        func_80025C80(base + func_80025D84(&a), &a);
        b.minute = 2;
        b.second = 0x42;
        b.sector = 0x33;
        func_80025C80(base + func_80025D84(&b), &b);
        Cutscene_PlayXAUntilButton_801364A8(&a, &b, 1, 0);
    }
    Sound_SetCDVolume_80086320(2);
    Cutscene_SetXAChannel_80136ED0(0);
    while (func_800240AC(9, 0, 0) == 0) {
    }
    Cutscene_SetXAChannel_80136ED0(0);
    while (func_800240AC(9, 0, 0) == 0) {
    }
    Cutscene_FadeOut_80137050(arg0);
    Cutscene_FreeObjects_80139E2C();
    Mem_Sfree_8008C144(D_8013C218_ringBuf);
    D_8013C218_ringBuf = 0;
    func_8002E7E0(D_8013C4F8_savedVSyncCallback);
    func_8002FB10(D_8013C4FC_savedGeomScreen);
    D_800EC410_game.db[0].primBase = (void *)0x801A8000; // the word after each OT
    D_800EC410_game.db[1].primBase = (void *)0x801C1000;
    p = &D_800EC060_roomGrid;
    p->unk24 = D_8013C500_savedDepthCue24;
    p->unk28 = D_8013C504_savedDepthCue28;
    p->unk20 = D_8013C508_savedBackColor;
    p->unk1C = D_8013C50C;
    Cutscene_RestoreTextClut_8013AAE0();
    Cutscene_SaveVram_8013BAF0(1);
    func_800286EC(0);
}
