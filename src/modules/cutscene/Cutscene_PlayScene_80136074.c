#include "ctx.h"
#include "cutscene.h"
#include "pad.h"
#include "game.h"

typedef struct {
    u8 draw[0x5C];
    u8 disp[0x14];
    u32 ot[0x1001];
    u8 pad[4];
} DrawBuf;


extern Game D_800EC410_game;
extern Pad D_800E53E0_pad;
extern s32 D_8013C4F0_cdMode;
extern Scene *D_8013C4F4_scene;
extern s32 D_8013C520_sceneVSyncRate;
extern s32 D_8013C524_vsyncRate;
extern void (*D_8013C21C_cmdHandlers[])(u16 *, u16 *);

extern s32 Cutscene_SetupScene_80136684(s32 *, s32);
extern s32 CdPosToInt(void *);
extern void CdIntToPos(s32, void *);
extern void Cutscene_StreamStart_8013644C(void *, s32);
extern s32 Cutscene_StreamNext_80136E68(void *, void *);
extern void Cutscene_EndScene_80136A38(s32);
extern void SetDispMask(s32);
extern s32 VSync(s32);
extern void Gfx_SwapBuffers_8005DF78(void);
extern void Cutscene_ClearObjectFlags_80139E80(void);
extern void Effects_Update_80069C4C(void);
extern void Effects_UpdatePools_8006AA58(void);
extern void StFreeRing(u16 *);
extern void StRingStatus(s16 *, s16 *);
extern void DrawSync(s32);
extern void PutDispEnv(void *);
extern void PutDrawEnv(void *);
extern void DrawOTag(void *);
extern void Pad_Update_80013254(s32);

// Scene table D_8013C100_scenes (0x1C bytes): +0 VSync rate, +1 stream ring sectors, +3 fade type, +4 "\DEMO\<name>.ALL;1", +8 ".STR;1", +0xC..+0x14 from the .ALL header (+0x10 flags: bit 0 CD mode 0x1A0, bit 1 XA audio, bit 2 isbg, bit 3 letterbox; +0x14 end frame), +0x18 STR position.
s32 Cutscene_PlayScene_80136074(s32 scene) {
    u16 *cmds;
    s32 tp;
    s32 header;
    s16 freeSectors;
    s16 overSectors;
    s32 flag;
    u32 pad;
    u32 cnt;
    u32 prev;
    s32 t;
    s32 old;
    u16 *p;
    u32 n;

    flag = 0;
    pad = flag;
    cnt = flag;

    while (Cutscene_SetupScene_80136684(&D_8013C4F0_cdMode, scene) != 0) {
    }

    CdIntToPos(CdPosToInt(&D_8013C4F4_scene->strPos) + 5, &D_8013C4F4_scene->strPos);
    Cutscene_StreamStart_8013644C(&D_8013C4F4_scene->strPos, D_8013C4F0_cdMode);
    tp = Cutscene_StreamNext_80136E68(&cmds, &header);
    if (tp != 0) {
        Cutscene_EndScene_80136A38(2);
        return 1;
    }

    SetDispMask(1);
    t = VSync(-1);
    D_800EC410_game.frame = 1;

    while (1) {
        Gfx_SwapBuffers_8005DF78();
        p = cmds;
        while (*p != 0) {
            // do/while(0): the extra loop depth weights p for register allocation; needed for the byte match
            do {
                D_8013C21C_cmdHandlers[((u8 *)p)[2]](p, p + 2);
            } while (0);

            p += *p;
        }

        Cutscene_ClearObjectFlags_80139E80();
        Effects_Update_80069C4C();
        Effects_UpdatePools_8006AA58();

        if (p[1] == 0xFFFF) {
            break;
        }

        if (D_8013C4F4_scene->hdr.endFrame != 0 && D_800EC410_game.frame >= D_8013C4F4_scene->hdr.endFrame) {
            Cutscene_EndScene_80136A38(0);
            return 1;
        }

        StFreeRing(cmds);

        if (prev != pad && (pad & 0x860)) {
            Cutscene_EndScene_80136A38(1);
            return 1;
        }

        D_800EC410_game.frame++;

        if (Cutscene_StreamNext_80136E68(&cmds, &header) != 0) {
            Cutscene_EndScene_80136A38(1);
            return 1;
        }

        if (flag) {
            n = cnt >> 1;
            flag = 0;
            cnt -= n * 2;

            do {
                StRingStatus(&freeSectors, &overSectors);

                if (overSectors >= 4) {
                    StFreeRing(cmds);

                    if (Cutscene_StreamNext_80136E68(&cmds, &header) != 0) {
                        Cutscene_EndScene_80136A38(1);
                        return 1;
                    }
                }
            } while (--n);
        }

        DrawSync(0);
        D_8013C524_vsyncRate = D_8013C520_sceneVSyncRate;
        PutDispEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx].disp);
        tp = t;
        PutDrawEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx].draw);
old = VSync(-1); n = tp; t = old; cnt += t - n;
        if (cnt >= 3) {
            flag = 1;
        }

        DrawOTag(&((DrawBuf *)((u8 *)&D_800EC410_game + D_800EC410_game.bufIdx * sizeof(DrawBuf)))->ot[0xFFF + 4]);
        DrawOTag((u8 *)&D_800EC410_game + D_800EC410_game.bufIdx * sizeof(DrawBuf) + 0x4080);
        Pad_Update_80013254(0);
        prev = pad;
        pad = (u16)D_800E53E0_pad.held | (D_800E53E0_pad.held2 << 16);
    }

    DrawSync(0);
    VSync(D_8013C524_vsyncRate);
    PutDispEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx].disp);
    PutDrawEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx].draw);
    Cutscene_EndScene_80136A38(0);
    return 0;
}
