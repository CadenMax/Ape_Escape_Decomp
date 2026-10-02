#include "ctx.h"
#include "cutscene.h"

typedef struct {
    CdlLOC pos;
    u32 size;
    char name[16];
} CdlFILE;

typedef struct {
    s32 timOfs;                         // sector offset of the TIM list from the .ALL start
    s32 timSize;                        // TIM list byte size; 0 = none
    s32 textOfs;                        // sector offset of the text block
    s32 textSize;                       // text block byte size; 0 = none
    s32 objectsOfs;                     // sector offset of the object table
    s32 objectsSize;                    // object table byte size
    SceneHdr sceneHdr;                  // the SceneHdr copied into Scene.hdr
} Hdr;

extern Scene *D_8013C4F4_scene;

extern s32 func_80026100(CdlFILE *, char *);
extern void Cutscene_CdReadStart_8013AE10(void *, CdlFILE *);
extern s32 Cutscene_CdReadBusy_8013AEF0(void);
extern s32 func_80025D84(CdlFILE *);
extern void func_80025C80(s32, CdlFILE *);
extern void Tim_LoadList_80068D70(void *);

s32 Cutscene_LoadSceneFiles_80136898(s32 sceneId) {
    CdlFILE file;
    s32 base;
    void *p2 = (void *)0x80148024;
    Hdr *hdr = (Hdr *)0x80148000;

    while (func_80026100(&file, D_8013C4F4_scene->allName) == 0) {
    }
    file.size = 0x800;
    Cutscene_CdReadStart_8013AE10(hdr, &file);
    while (Cutscene_CdReadBusy_8013AEF0() != 0) {
    }
    D_8013C4F4_scene->hdr = hdr->sceneHdr;
    base = func_80025D84(&file);
    if (hdr->timSize != 0) {
        func_80025C80(base + hdr->timOfs, &file);
        file.size = hdr->timSize;
        Cutscene_CdReadStart_8013AE10(p2, &file);
        while (Cutscene_CdReadBusy_8013AEF0() != 0) {
        }
        Tim_LoadList_80068D70(p2);
    }
    if (hdr->textSize != 0) {
        func_80025C80(base + hdr->textOfs, &file);
        file.size = hdr->textSize;
        Cutscene_CdReadStart_8013AE10((void *)0x80193000, &file);
        while (Cutscene_CdReadBusy_8013AEF0() != 0) {
        }
    }
    func_80025C80(base + hdr->objectsOfs, &file);
    file.size = hdr->objectsSize;
    Cutscene_CdReadStart_8013AE10((void *)0x80148000, &file);
    while (Cutscene_CdReadBusy_8013AEF0() != 0) {
    }
    while (func_80026100(&file, D_8013C4F4_scene->strName) == 0) {
    }
    D_8013C4F4_scene->strPos = file.pos;
    return 0;
}
