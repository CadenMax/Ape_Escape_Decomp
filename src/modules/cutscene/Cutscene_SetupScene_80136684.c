#include "ctx.h"
#include "cutscene.h"

extern Scene D_8013C100_scenes[];
extern Scene *D_8013C4F4_scene;
extern s32 D_8013C520_sceneVSyncRate;
extern s32 D_8013C524_vsyncRate;

extern void Cutscene_SaveRestoreVram_8013BAF0(s32);
extern void Cutscene_SaveRenderState_801365FC(void);
extern void Cutscene_ClearWords_8013AB38(void *, s32);
extern void Mem_Init_8008C0FC(void);
extern void func_800A3830(s32);
extern s32 Cutscene_LoadSceneFiles_80136898(s32);
extern void Cutscene_BindObjects_8013998C(void *);
extern void Cutscene_AllocWork_80137DA0(void);
extern void Cutscene_StreamInit_80136000(void *, s16);
extern void Cutscene_SetXAChannel_80136ED0(s32);
extern void Sound_SetCDVolume_80086320(s32);
extern s32 CdControlB(s32, s32, s32);
extern void Cutscene_FadeInBars_80136F08(void);
extern void Cutscene_InitDisplay_80136C2C(void);
extern void Cutscene_LoadText_8013A910(void *);

s32 Cutscene_SetupScene_80136684(s32 *mode, s32 sceneId) {
    u8 temp;

    Cutscene_SaveRestoreVram_8013BAF0(0);
    Cutscene_SaveRenderState_801365FC();
    Cutscene_ClearWords_8013AB38((void *)0x80193000, 0x800);
    Mem_Init_8008C0FC();
    func_800A3830(1);
    D_8013C4F4_scene = &D_8013C100_scenes[sceneId];

    if (Cutscene_LoadSceneFiles_80136898(sceneId) != 0) {
        return 1;
    }

    temp = D_8013C4F4_scene->vsyncRate;
    D_8013C524_vsyncRate = temp;
    D_8013C520_sceneVSyncRate = temp;
    Cutscene_BindObjects_8013998C((void *)0x80148000);
    Cutscene_AllocWork_80137DA0();
    Cutscene_StreamInit_80136000(0, D_8013C4F4_scene->ringSectors);
    *mode = 0x120;

    if (D_8013C4F4_scene->hdr.flags.w & 1) {
        *mode = 0x1A0;
    }

    if ((D_8013C4F4_scene->hdr.flags.w >> 1) & 1) {
        *mode |= 0x48;
        Cutscene_SetXAChannel_80136ED0(1);
    }

    Sound_SetCDVolume_80086320(-1);

    while (CdControlB(0xC, 0, 0) == 0) {
    }

    Cutscene_FadeInBars_80136F08();
    Cutscene_InitDisplay_80136C2C();
    Cutscene_LoadText_8013A910((void *)0x80193000);
    return 0;
}
