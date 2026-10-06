#include "ctx.h"
#include "roomgrid.h"
#include "pad.h"
#include "roommodel.h"
#include "game.h"

typedef struct {
    s32 file;                           // HED file id (Cd_FilePos)
    s32 unk4;
    u32 flags;                          // scene flags; bit 1 = XA audio
    s32 endFrame;                       // end frame; 0 = none. Only entry 0 is read (alias D_8013C2C0_frameLimit), and every entry holds 0
    u8 cdFile[0x18];                    // CdlFILE (pos + size) filled by Cd_FilePos
} Movie;

typedef struct {
    u8 draw[0x5C];
    u8 disp[0x14];
    u32 ot[0x1001];
    u8 pad[4];
} DrawBuf;


extern Game D_800EC410_game;
extern Pad D_800E53E0_pad;
extern CutsceneReq D_800F5B60_cutsceneReq;
extern Movie D_8013C2B4_inGameScenes[];
extern s32 D_8013C4FC_savedGeomScreen;
extern u8 D_8013C0EC_strDemoError[];
extern s32 D_8013C510_inGameSavedDepthCue24;
extern s32 D_8013C514_inGameSavedDepthCue28;
extern s32 D_8013C524_vsyncRate;
extern u32 D_8013C2C0_frameLimit;
extern void *D_8013C228_cmdSetCameraHandler;
extern RoomModel *D_800B4E24_roomModels;
extern void (*D_8013C21C_cmdHandlers[])(u16 *, u16 *);

extern void Gfx_WaitFlip_8005DEBC(void);
extern s32 func_800315F0(void);
extern void func_800A3800(void *);
extern void func_800A37E0(s32);
extern void Cd_FilePos_80012C0C(void *, s32);
extern void Cutscene_SetLetterboxClip_801378D8(void);
extern void Cutscene_StreamInit_80136000(s32, s32);
extern void Cutscene_LoadObjects_8013998C(void *);
extern u8 *Mem_Smalloc_8008C17C(s32);
extern void Cutscene_LoadText_8013A910(s32);
extern void Cutscene_CmdSetCameraScaled_80138114(void);
extern void Cutscene_SetXAChannel_80136ED0(s32);
extern void Sound_SetCDVolume_80086320(s32);
extern s32 func_8002431C(s32, s32, s32);
extern s32 func_80025D84(void *);
extern s32 func_80025C80(s32, void *);
extern void Cutscene_StreamStart_8013644C(s32, s32);
extern s32 Cutscene_StreamNext_80136E68(void *, void *);
extern void Cutscene_ClearScreens_80137AC4(void);
extern s32 func_8002E540(s32);
extern void Gfx_SwapBuffers_8005DF78(void);
extern void RoomModels_Draw_80016F54(void);
extern void Hud_Draw_8005E120(void);
extern void StageActor_Update_8005AD08(void);
extern void Effects_Update_80069C4C(void);
extern void Effects_UpdatePools_8006AA58(void);
extern void Vram_AnimateTextures_80069258(void);
extern void func_80025ED0(u16 *);
extern void func_80025F80(s16 *, s16 *);
extern void func_800286EC(s32);
extern void func_80028F1C(void *);
extern void func_80028D50(void *);
extern void func_80028CE0(void *);
extern void Pad_Update_80013254(s32);
extern void Cutscene_EndInGame_80137950(s32, u8 *);

// In-game scene table D_8013C2B4_inGameScenes (0x28 bytes): +0 HED file id (0x1C6-0x1CB, 0x1CE, 0x1CC, ...), +4 ring sectors 0x1E, +8 flags (bit 1 XA audio), +0xC end frame, +0x10 CdlFILE filled by Cd_FilePos.
s32 Cutscene_PlayInGame_801372A8(s32 scene) {
    u16 *cmds;
    s32 header;
    s16 freeSectors;
    s16 overSectors;
    s32 flag;
    u8 *buf;
    u32 pad;
    u32 prev;
    u32 cnt;
    s32 mode;
    s32 t;
    u32 n;
    u16 *p;
    s32 x;
    s32 i;
    s32 t24, t28;

    flag = 0;
    buf = (u8 *)flag;
    pad = flag;
    cnt = flag;
    Gfx_WaitFlip_8005DEBC();
    D_8013C4FC_savedGeomScreen = func_800315F0();
    if (D_800F5B60_cutsceneReq.objects == 0) {
        func_800A3800(D_8013C0EC_strDemoError);
        func_800A37E0(1);
    }
    Cd_FilePos_80012C0C(D_8013C2B4_inGameScenes[scene].cdFile, D_8013C2B4_inGameScenes[scene].file);
    mode = 0x120;
    Cutscene_SetLetterboxClip_801378D8();
    Cutscene_StreamInit_80136000(0, 0);
    Cutscene_LoadObjects_8013998C(D_800F5B60_cutsceneReq.objects);
    switch (scene) {
    case 1:
    case 3:
    case 8:
        D_800F5B60_cutsceneReq.text = D_800F5B60_cutsceneReq.text50;
        break;
    case 12:
        buf = Mem_Smalloc_8008C17C(D_800EC410_game.modelCount);
        for (i = D_800EC410_game.modelCount - 1; i >= 0; i--) {
            buf[i] = (*D_800B4E24_roomModels[i].model & 0xF0000) >> 16;
            *D_800B4E24_roomModels[i].model |= 0xF0000;
        }
        break;
    }
    if (D_800F5B60_cutsceneReq.text != 0) {
        Cutscene_LoadText_8013A910(D_800F5B60_cutsceneReq.text);
    }
    if (scene == 6) {
        D_8013C228_cmdSetCameraHandler = Cutscene_CmdSetCameraScaled_80138114;
    }
    if ((D_8013C2B4_inGameScenes[scene].flags >> 1) & 1) {
        mode |= 0x48;
        Cutscene_SetXAChannel_80136ED0(1);
    }
    Sound_SetCDVolume_80086320(-1);
    while (func_8002431C(0xC, 0, 0) == 0) {
    }
    Cutscene_StreamStart_8013644C(func_80025C80(func_80025D84(D_8013C2B4_inGameScenes[scene].cdFile) + 5, D_8013C2B4_inGameScenes[scene].cdFile), mode);
    if (Cutscene_StreamNext_80136E68(&cmds, &header) != 0) {
        // two nested do/while(0): the loop depth weights x and buf for register allocation; needed for the byte match
        do { do { Cutscene_EndInGame_80137950(x, buf); } while (0); } while (0);
        return 1;
    }
    t24 = D_800EC060_roomGrid.fogScale;
    t28 = D_800EC060_roomGrid.fogStart;
    D_800EC060_roomGrid.fogScale = 0xF000;
    D_800EC060_roomGrid.fogStart = 0x1000;
    D_800EC060_roomGrid.unk2C = 0x4400;
    D_8013C510_inGameSavedDepthCue24 = t24;
    D_8013C514_inGameSavedDepthCue28 = t28;
    Cutscene_ClearScreens_80137AC4();
    D_8013C524_vsyncRate = 2;
    t = func_8002E540(-1);
    D_800EC410_game.frame = 1;
    while (1) {
        Gfx_SwapBuffers_8005DF78();
        p = cmds;
        while (*p != 0) {
            D_8013C21C_cmdHandlers[((u8 *)p)[2]](p, p + 2);
            p += *p;
        }
        RoomModels_Draw_80016F54();
        Hud_Draw_8005E120();
        if (D_800EC410_game.room != 0x46) {
            StageActor_Update_8005AD08();
        }
        Effects_Update_80069C4C();
        Effects_UpdatePools_8006AA58();
        Vram_AnimateTextures_80069258();
        if (p[1] == 0xFFFF) {
            break;
        }
        if (D_8013C2C0_frameLimit != 0 && D_800EC410_game.frame >= D_8013C2C0_frameLimit) {
            goto fail;
        }
        func_80025ED0(cmds);
        D_800EC410_game.frame++;
        while (Cutscene_StreamNext_80136E68(&cmds, &header) != 0) {
        }
        if (flag) {
            n = cnt >> 1;
            flag = 0;
            cnt -= n * 2;
            do {
                func_80025F80(&freeSectors, &overSectors);
                if (overSectors >= 4) {
                    func_80025ED0(cmds);
                    while (Cutscene_StreamNext_80136E68(&cmds, &header) != 0) {
                    }
                }
            } while (--n);
        }
        func_800286EC(0);
        n = t;
        func_8002E540(D_8013C524_vsyncRate);
        func_80028F1C(&D_800EC410_game.db[D_800EC410_game.bufIdx].disp);
        func_80028D50(&D_800EC410_game.db[D_800EC410_game.bufIdx].draw);
        t = func_8002E540(-1);
        cnt += t - n;
        if (cnt >= 3) {
            flag = 1;
        }
        func_80028CE0(&D_800EC410_game.db[D_800EC410_game.bufIdx].ot[0xFFF]);
        Pad_Update_80013254(0);
        prev = pad;
        pad = (u16)D_800E53E0_pad.held | (D_800E53E0_pad.held2 << 16);
        if (prev != pad && (pad & 0x860)) {
fail:
            Cutscene_EndInGame_80137950(x, buf);
            return 1;
        }
    }
    func_800286EC(0);
    func_8002E540(D_8013C524_vsyncRate);
    func_80028F1C(&D_800EC410_game.db[D_800EC410_game.bufIdx].disp);
    func_80028D50(&D_800EC410_game.db[D_800EC410_game.bufIdx].draw);
    func_80028CE0(&((DrawBuf *)((u8 *)&D_800EC410_game + D_800EC410_game.bufIdx * sizeof(DrawBuf)))->ot[0xFFF + 4]);
    D_800EC410_game.bufIdx ^= 1;
    Cutscene_EndInGame_80137950(x, buf);
    Gfx_SwapBuffers_8005DF78();
    return 0;
}
