#include "ctx.h"

typedef struct {
    u8 minute;
    u8 second;
    u8 sector;
    u8 track;
} CdlLOC;

typedef struct {
    CdlLOC pos;
    u32 size;
    char name[16];
} CdlFILE;

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec3;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    Vec3 unkC;
    CdlLOC unk18;
} Ctx;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    Vec3 unk18;
} Hdr;

extern Ctx *D_8013C4F4_scene;

extern s32 func_80026100(CdlFILE *, s32);
extern void Cutscene_CdReadStart_8013AE10(void *, CdlFILE *);
extern s32 Cutscene_CdReadBusy_8013AEF0(void);
extern s32 func_80025D84(CdlFILE *);
extern void func_80025C80(s32, CdlFILE *);
extern void Tim_LoadList_80068D70(void *);

s32 Cutscene_LoadSceneFiles_80136898(s32 arg0) {
    CdlFILE file;
    s32 base;
    void *p2 = (void *)0x80148024;
    Hdr *hdr = (Hdr *)0x80148000;

    while (func_80026100(&file, D_8013C4F4_scene->unk4) == 0) {
    }
    file.size = 0x800;
    Cutscene_CdReadStart_8013AE10(hdr, &file);
    while (Cutscene_CdReadBusy_8013AEF0() != 0) {
    }
    D_8013C4F4_scene->unkC = hdr->unk18;
    base = func_80025D84(&file);
    if (hdr->unk4 != 0) {
        func_80025C80(base + hdr->unk0, &file);
        file.size = hdr->unk4;
        Cutscene_CdReadStart_8013AE10(p2, &file);
        while (Cutscene_CdReadBusy_8013AEF0() != 0) {
        }
        Tim_LoadList_80068D70(p2);
    }
    if (hdr->unkC != 0) {
        func_80025C80(base + hdr->unk8, &file);
        file.size = hdr->unkC;
        Cutscene_CdReadStart_8013AE10((void *)0x80193000, &file);
        while (Cutscene_CdReadBusy_8013AEF0() != 0) {
        }
    }
    func_80025C80(base + hdr->unk10, &file);
    file.size = hdr->unk14;
    Cutscene_CdReadStart_8013AE10((void *)0x80148000, &file);
    while (Cutscene_CdReadBusy_8013AEF0() != 0) {
    }
    while (func_80026100(&file, D_8013C4F4_scene->unk8) == 0) {
    }
    D_8013C4F4_scene->unk18 = file.pos;
    return 0;
}
