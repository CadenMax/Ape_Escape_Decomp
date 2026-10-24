// cutscene_play.c: the cutscene player's scene playback: the XA/CD stream, scene setup and teardown, the story
// scenes of mode 0x1A and the in-stage scenes, 0x80136000-0x80137B3C, Cutscene_StreamInit_80136000 ..
// Cutscene_ClearScreens_80137AC4 in address order (18 functions). One of the developers' original files, recovered
// from the link layout: it opens the module, at its load address; 1 nop word pad it out to a 16-byte boundary,
// ending the object (build/tu-map/bns.tsv). Every object starts 16-aligned here, so only 4 of its function starts
// could begin an object unseen (16-aligned, no padding before them); none of them shows anything either way, so it
// is one file as far as the layout shows. The file name is ours: no string in the module names a source file. It
// builds in 2 parts (docs/build.md), because no single setting of this build reproduces the whole file: most of it
// with GCC 2.8.1 -O2 -G0 -mhard-float and gas; Cutscene_EndScene_80136A38: GCC 2.8.1 -O2 -G0 with maspsx.
#include "ctx.h"
#include "cutscene.h"
#include "pad.h"
#include "game.h"
#include "roomgrid.h"
#include "libgpu.h"
#include "roommodel.h"

typedef struct {
    u8 draw[0x5C];
    u8 disp[0x14];
    u32 ot[0x1001];
    u8 pad[4];
} DrawBuf;

typedef struct Pos {u8 m,s,f,pad[5];} Pos;

typedef struct Params {u8 a,b;u16 c;} Params;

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

typedef struct {
    RECT clip;
    s16 ofs[2];
    RECT tw;
    u16 tpage;
    u8 dtd;
    u8 dfe;
    u8 isbg;
    u8 r0, g0, b0;
    u32 dr_env[16];
} MYDRAWENV;

typedef struct {
    RECT disp;
    RECT screen;
    u8 isinter;
    u8 isrgb24;
    u8 pad0, pad1;
} MYDISPENV;

typedef struct {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    void *ptr;
    MYDRAWENV draw;
    MYDISPENV disp;
    u32 buf[0xFFE];
} DB;

typedef struct {
    s16 v[4];
} Q8;

typedef struct {
    s32 y;
    s32 h;
} Marg;

typedef struct {
    u8 pad[0x3C0];
    s16 fogScale;                       // scratchpad draw block +0x3C0
    s16 fogStart;                       // scratchpad draw block +0x3C2
} Scratch;

typedef struct { u8 mode; u8 value; u16 pad; } Command;

typedef struct {
    u8 r, g, b, cd;
} Col;

typedef struct {
    s32 file;                           // HED file id (Cd_FilePos)
    s32 unk4;
    u32 flags;                          // scene flags; bit 1 = XA audio
    s32 endFrame;                       // end frame; 0 = none. Only entry 0 is read (alias D_8013C2C0_frameLimit), and every entry holds 0
    u8 cdFile[0x18];                    // CdlFILE (pos + size) filled by Cd_FilePos
} Movie;

typedef struct UnkStruct800EC410 {
    u8 unk0[0x18];
    s16 drawOfsX;                       // DRAWENV.ofs[0] of draw buffer 0 (p + 0x4078 = buffer 1)
    s16 drawOfsY;                       // DRAWENV.ofs[1]: 0 for buffer 0, 0x100 for buffer 1
} UnkStruct800EC410;

extern void *D_8013C218_ringBuf;
extern Game D_800EC410_game;
extern Pad D_800E53E0_pad;
extern s32 D_8013C4F0_cdMode;
extern Scene *D_8013C4F4_scene;
extern s32 D_8013C520_sceneVSyncRate;
extern s32 D_8013C524_vsyncRate;
extern void (*D_8013C21C_cmdHandlers[])(u16 *, u16 *);
extern s32 D_8013C4F8_savedVSyncCallback;
extern s32 D_8013C4FC_savedGeomScreen;
extern s32 D_8013C500_savedDepthCue24;
extern s32 D_8013C504_savedDepthCue28;
extern RoomColour D_8013C508_savedBackColor;
extern RoomColour D_8013C50C_savedFogColor;
extern Scene D_8013C100_scenes[];
extern CdlLOC D_8013C1C0_end3StrPos;
extern u8 D_800EC420_gameDb[];
extern Q8 D_8013C0C0_doubleBufferRect;
extern CutsceneReq D_800F5B60_cutsceneReq;
extern Movie D_8013C2B4_inGameScenes[];
extern u8 D_8013C0EC_strDemoError[];
extern s32 D_8013C510_inGameSavedDepthCue24;
extern s32 D_8013C514_inGameSavedDepthCue28;
extern u32 D_8013C2C0_frameLimit;
extern void *D_8013C228_cmdSetCameraHandler;
extern RoomModel *D_800B4E24_roomModels;

extern void *Mem_Smalloc_8008C17C(int);
extern void StSetRing(void *, int);
extern void StSetStream(int, int, int, int, int);
extern s32 CdPosToInt(CdlLOC *);
extern void CdIntToPos(s32, CdlLOC *);
extern void SetDispMask(s32);
extern s32 VSync(s32);
extern void Gfx_SwapBuffers_8005DF78(void);
extern void Cutscene_ClearObjectFlags_80139E80(void);
extern void Effects_Update_80069C4C(void);
extern void Effects_UpdatePools_8006AA58(void);
extern void StFreeRing(u16 *);
extern void StRingStatus(s16 *, s16 *);
extern void DrawSync(s32 arg0);
extern void PutDispEnv(void *);
extern void PutDrawEnv(void *);
extern void DrawOTag(void *);
extern void Pad_Update_80013254(s32);
extern s32 CdControl(s32, s32, s32);
extern s32 CdSync(s32,void*);
extern s32 CdRead2(s32);
extern s32 CdReady(s32,void*);
extern s32 CdControlB(s32, s32, s32);
extern void VSyncCallback(s32);
extern s32 ReadGeomScreen(void);
extern void Cutscene_SaveRestoreVram_8013BAF0(s32);
extern void Cutscene_ClearWords_8013AB38(void *, s32);
extern void Mem_Init_8008C0FC(void);
extern void func_800A3830(s32);
extern void Cutscene_BindObjects_8013998C(void *);
extern void Cutscene_AllocWork_80137DA0(void);
extern void Sound_SetCDVolume_80086320(s32);
extern void Cutscene_LoadText_8013A910(void *);
extern void MoveImage(RECT *arg0, s32 arg1, s32 arg2);
extern s32 CdSearchFile(CdlFILE *, char *);
extern void Cutscene_CdReadStart_8013AE10(void *, CdlFILE *);
extern s32 Cutscene_CdReadBusy_8013AEF0(void);
extern void Tim_LoadList_80068D70(void *);
extern void StUnSetRing(void);
extern void Cutscene_FreeObjects_80139E2C(void);
extern void Mem_Sfree_8008C144(void *);
extern void SetGeomScreen(s32);
extern void Cutscene_RestoreTextClut_8013AAE0(void);
extern void memset(void *, s32, s32);
extern void SetGeomOffset(s32, s32);
extern void SetDefDrawEnv(void *, s32, s32, s32, s32);
extern void SetDefDispEnv(MYDISPENV *, s32, s32, s32, s32);
extern void SetBackColor(s32, s32, s32);
extern void SetColorMatrix(void *);
extern s32 StGetNext(s32 arg0, s32 arg1);
extern void Cutscene_DrawBars_8009BAA8(s32, s32, s32);
extern void Cutscene_CmdFadeTile_801383D4(RECT *, Col *);
extern void Gfx_WaitFlip_8005DEBC(void);
extern void printf(void *);
extern void exit(s32);
extern void Cd_FilePos_80012C0C(void *, s32);
extern void Cutscene_CmdSetCameraScaled_80138114(void);
extern void RoomModels_Draw_80016F54(void);
extern void Hud_Draw_8005E120(void);
extern void Boss_Update_8005AD08(void);
extern void Vram_AnimateTextures_80069258(void);
extern void Cutscene_EndRoomFixup_8005BC30(void);
extern void Gfx_InitBuffers_8005D00C(void);
extern void ClearImage(RECT *rect, s32 r, s32 g, s32 b);

void Cutscene_StreamStart_8013644C(s32 pos, s32 mode);
s32 Cutscene_SetupScene_80136684(s32 *mode, s32 sceneId);
s32 Cutscene_LoadSceneFiles_80136898(s32 sceneId);
void Cutscene_EndScene_80136A38(s32 arg0);
void Cutscene_InitDisplay_80136C2C(void);
s32 Cutscene_StreamNext_80136E68(s32 addr, s32 header);
void Cutscene_SetXAChannel_80136ED0(u8 value);
void Cutscene_FadeInBars_80136F08(void);
void Cutscene_FadeOut_80137050(s32 arg0);
void Cutscene_SetLetterboxClip_801378D8(void);
void Cutscene_EndInGame_80137950(s32 arg0, u8 *savedFlags);
void Cutscene_ClearScreens_80137AC4(void);

// ---- Story scenes ---------------------------------------------------------

void Cutscene_StreamInit_80136000(void *arg0, s32 nSectors) {
    s32 count;

    count = nSectors;
    if (count == 0) {
        count = 0x28;
    }

    if (D_8013C218_ringBuf == 0) {
        D_8013C218_ringBuf = Mem_Smalloc_8008C17C(count << 11);
    }

    StSetRing(D_8013C218_ringBuf, count);
    StSetStream(0, 0, -1, 0, 0);
}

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
    Cutscene_StreamStart_8013644C((s32)&D_8013C4F4_scene->strPos, D_8013C4F0_cdMode);
    tp = Cutscene_StreamNext_80136E68((s32)&cmds, (s32)&header);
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

        if (Cutscene_StreamNext_80136E68((s32)&cmds, (s32)&header) != 0) {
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

                    if (Cutscene_StreamNext_80136E68((s32)&cmds, (s32)&header) != 0) {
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

void Cutscene_StreamStart_8013644C(s32 pos, s32 mode) {
    do {
        while (CdControl(2, pos, 0) == 0) {
            ;
        }

        CdSync(0, 0);
    } while (CdRead2(mode) == 0);
}

void Cutscene_PlayXAUntilButton_801364A8(Pos *start,Pos *end,s32 channel,s32 restart){
 u8 result[8];Pos pos;Params params={1,channel,0};u32 limit,i;
 
 CdPosToInt((CdlLOC *)start);limit=CdPosToInt((CdlLOC *)end);

 do{
 if(restart){
 i=0;do{ s32 status;
 CdControl(13,(s32)&params,0);CdControl(21,(s32)start,0);CdControl(27,0,0);
 status=CdSync(0,0);i++;if(status==2)break;
 }while(i<100);

 CdReady(0,0);restart=0;
 }

 CdControl(16,0,(s32)result);
 pos.m=result[0];pos.s=result[1];pos.f=result[2];

 if((u32)CdPosToInt((CdlLOC *)&pos)>limit)restart=1;
 Pad_Update_80013254(0);
 }while(!((u16)D_800E53E0_pad.held|(D_800E53E0_pad.held2<<16)));

 CdControlB(9,0,0);
}

void Cutscene_SaveRenderState_801365FC(void) {
    RoomGrid *p;

    D_8013C4F8_savedVSyncCallback = ((s32 (*)(s32))VSyncCallback)(0);
    D_8013C4FC_savedGeomScreen = ReadGeomScreen();
    p = &D_800EC060_roomGrid;
    D_8013C508_savedBackColor = p->backColour;
    D_8013C50C_savedFogColor = p->fogColour;
    D_8013C500_savedDepthCue24 = p->fogScale;
    D_8013C504_savedDepthCue28 = p->fogStart;
}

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

void Cutscene_CopyFrontBuffer_801367F0(void) {
    RECT src;
    RECT rect;

    rect.x = 0;
    rect.y = D_800EC410_game.db[D_800EC410_game.bufIdx].disp.disp.y;
    rect.w = 0x180;
    rect.h = 0x100;
    src = rect;
    MoveImage(&src, 0, D_800EC410_game.db[D_800EC410_game.bufIdx ^ 1].disp.disp.y);
}

s32 Cutscene_LoadSceneFiles_80136898(s32 sceneId) {
    CdlFILE file;
    s32 base;
    void *p2 = (void *)0x80148024;
    Hdr *hdr = (Hdr *)0x80148000;

    while (CdSearchFile(&file, D_8013C4F4_scene->allName) == 0) {
    }

    file.size = 0x800;
    Cutscene_CdReadStart_8013AE10(hdr, &file);

    while (Cutscene_CdReadBusy_8013AEF0() != 0) {
    }

    D_8013C4F4_scene->hdr = hdr->sceneHdr;
    base = CdPosToInt((CdlLOC *)&file);

    if (hdr->timSize != 0) {
        CdIntToPos(base + hdr->timOfs, (CdlLOC *)&file);
        file.size = hdr->timSize;
        Cutscene_CdReadStart_8013AE10(p2, &file);

        while (Cutscene_CdReadBusy_8013AEF0() != 0) {
        }

        Tim_LoadList_80068D70(p2);
    }

    if (hdr->textSize != 0) {
        CdIntToPos(base + hdr->textOfs, (CdlLOC *)&file);
        file.size = hdr->textSize;
        Cutscene_CdReadStart_8013AE10((void *)0x80193000, &file);

        while (Cutscene_CdReadBusy_8013AEF0() != 0) {
        }
    }

    CdIntToPos(base + hdr->objectsOfs, (CdlLOC *)&file);
    file.size = hdr->objectsSize;
    Cutscene_CdReadStart_8013AE10((void *)0x80148000, &file);

    while (Cutscene_CdReadBusy_8013AEF0() != 0) {
    }
    while (CdSearchFile(&file, D_8013C4F4_scene->strName) == 0) {
    }

    D_8013C4F4_scene->strPos = file.pos;
    return 0;
}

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
        Cutscene_PlayXAUntilButton_801364A8((Pos *)&a, (Pos *)&b, 1, 0);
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

// ---- Display, stream and fades --------------------------------------------

void Cutscene_InitDisplay_80136C2C(void) {
    Marg m;
    Q8 q;
    u8 buf[0x20];
    MYDRAWENV *draw0;
    MYDRAWENV *draw1;
    DB *db;
    u32 bg;
    Scratch *sc = (Scratch *)0x1F800000;

    q = D_8013C0C0_doubleBufferRect; // copied, never used; the original performs the copy, needed for the byte match
    memset(buf, 0, 0x20);
    SetGeomScreen(0x148);
    SetGeomOffset(0xC0, 0x80);

    if (D_8013C4F4_scene->hdr.flags.b.letterbox == 1) {
        m.y = 0x1E;
        m.h = 0x3C;
    } else {
        m.h = 0;
        m.y = 0;
    }

    draw0 = ((MYDRAWENV *)&D_800EC420_gameDb);
    SetDefDrawEnv(((MYDRAWENV *)&D_800EC420_gameDb), 0, m.y, 0x180, 0x100 - m.h);
    SetDefDispEnv((MYDISPENV *)((u8 *)draw0 + 0x5C), 0, 0x100, 0x180, 0x100);
    draw1 = (MYDRAWENV *)((u8 *)draw0 + 0x4078);
    db = (DB *)((u8 *)draw0 - 0x10);
    db[0].draw.ofs[1] = 0;
    db[0].draw.ofs[0] = 0;
    SetDefDrawEnv(draw1, 0, m.y + 0x100, 0x180, 0x100 - m.h);
    SetDefDispEnv((MYDISPENV *)((u8 *)draw1 + 0x5C), 0, 0, 0x180, 0x100);
    db[1].disp.screen.y = 0x14;
    db[0].disp.screen.y = 0x14;
    db[1].draw.ofs[0] = 0;
    db[1].draw.ofs[1] = 0x100;
    db[1].disp.screen.h = 0x100;
    db[0].disp.screen.h = 0x100;
    db[1].ptr = (void *)0x801C6000;
    db[2].ptr = (void *)0x801DF000;
    db[1].draw.dtd = 1;
    db[0].draw.dtd = 1;
    db[1].draw.dfe = 0;
    db[0].draw.dfe = 0;
    bg = D_8013C4F4_scene->hdr.flags.b.isbg;
    db[1].disp.isinter = 0;
    db[0].disp.isinter = 0;
    draw0->r0 = 0;
    draw0->g0 = 0;
    draw0->b0 = 0;
    draw1->r0 = 0;
    draw1->g0 = 0;
    draw1->b0 = 0;
    D_800EC060_roomGrid.backColour.pad = 0;
    D_800EC060_roomGrid.backColour.b = 0xFF;
    D_800EC060_roomGrid.backColour.g = 0xFF;
    D_800EC060_roomGrid.backColour.r = 0xFF;
    db[1].draw.isbg = bg;
    db[0].draw.isbg = bg;
    SetBackColor(0xFF, 0xFF, 0xFF);
    SetColorMatrix(buf);
    D_800EC060_roomGrid.fogScale = 0;
    D_800EC060_roomGrid.fogStart = 0x2000;
    sc->fogScale = D_800EC060_roomGrid.fogScale;
    sc->fogStart = D_800EC060_roomGrid.fogStart;
    *(s32 *)&D_800EC060_roomGrid.fogColour = 0;
    DrawSync(0);
}

s32 Cutscene_StreamNext_80136E68(s32 addr, s32 header) {
    u32 count;

    count = 0;

    while (StGetNext(addr, header) != 0) {
        if (count++ > 0x16E360U) {
            return 1;
        }
    }

    return 0;
}

void Cutscene_SetXAChannel_80136ED0(u8 value) {
    Command command = {1, value, 0};
    CdControlB(0xD, (s32)&command, 0);
}

void Cutscene_FadeInBars_80136F08(void) {
    s32 i = 0;

    if ((D_8013C4F4_scene->hdr.flags.w >> 3) & 1) {
        D_800EC410_game.bufIdx ^= 1;
        Cutscene_CopyFrontBuffer_801367F0();
        DrawSync(i);
        D_800EC410_game.db[1].draw.isbg = 0;
        D_800EC410_game.db[0].draw.isbg = 0;

        do {
            Gfx_SwapBuffers_8005DF78();
            Cutscene_DrawBars_8009BAA8(0x1E, 0x1E, i);
            DrawSync(0);
            VSync(0);
            PutDispEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx].disp);
            PutDrawEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx].draw);
            DrawOTag(&D_800EC410_game.db[D_800EC410_game.bufIdx].ot[0xFFF]);
            i += 4;
        } while (i < 0x100);

        D_800EC410_game.db[1].draw.isbg = 1;
        D_800EC410_game.db[0].draw.isbg = 1;
    }
}

void Cutscene_FadeOut_80137050(s32 arg0) {
    Col col;
    RECT r;
    s32 n;
    s32 i;

    if ((D_8013C4F4_scene->hdr.flags.w >> 3) & 1) {
        n = 0x100;
    } else {
        n = (arg0 != 0) << 8;
    }

    switch (D_8013C4F4_scene->fadeType) {
    case 2:
    case 3:
    case 6:
        col.cd = 1;
        break;
    case 1:
    case 4:
    case 5:
        col.cd = 2;
        break;
    case 0:
    case 7:
    case 8:
        n = 1;
        col.cd = 0;
        break;
    }

    DrawSync(0);
    VSync(D_8013C524_vsyncRate);
    i = 0;
    PutDispEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx].disp);
    PutDrawEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx].draw);
    Cutscene_CopyFrontBuffer_801367F0();
    SetDefDrawEnv(&D_800EC410_game.db[0].draw, i, i, 0x180, 0x100);
    SetDefDrawEnv(&D_800EC410_game.db[1].draw, i, 0x100, 0x180, 0x100);
    D_800EC410_game.db[1].draw.isbg = 0;
    D_800EC410_game.db[0].draw.isbg = 0;
    Gfx_SwapBuffers_8005DF78();
    DrawSync(i);

    for (; i < n; i += 4) {
        col.b = i;
        col.g = i;
        col.r = i;
        Cutscene_CmdFadeTile_801383D4(&r, &col);
        DrawSync(0);
        VSync(D_8013C524_vsyncRate);
        PutDispEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx].disp);
        PutDrawEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx].draw);
        DrawOTag(&D_800EC410_game.db[D_800EC410_game.bufIdx].ot[0xFFF]);

        if (col.cd == 0) {
            return;
        }

        Gfx_SwapBuffers_8005DF78();
    }

    D_800EC410_game.db[1].draw.isbg = 1;
    D_800EC410_game.db[0].draw.isbg = 1;
}

// ---- In-stage scenes ------------------------------------------------------

// In-game scene table D_8013C2B4_inGameScenes (0x28 bytes): +0 HED file id (0x1C6-0x1CB, 0x1CE, 0x1CC, ...), +4 0x1E in all 14 entries (not read: this function calls Cutscene_StreamInit(0, 0), i.e. 0x28 sectors), +8 flags (bit 1 XA audio), +0xC end frame, +0x10 CdlFILE filled by Cd_FilePos.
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
    D_8013C4FC_savedGeomScreen = ReadGeomScreen();

    if (D_800F5B60_cutsceneReq.objects == 0) {
        printf(D_8013C0EC_strDemoError);
        exit(1);
    }

    Cd_FilePos_80012C0C(D_8013C2B4_inGameScenes[scene].cdFile, D_8013C2B4_inGameScenes[scene].file);
    mode = 0x120;
    Cutscene_SetLetterboxClip_801378D8();
    Cutscene_StreamInit_80136000(0, 0);
    Cutscene_BindObjects_8013998C(D_800F5B60_cutsceneReq.objects);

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
        Cutscene_LoadText_8013A910((void *)D_800F5B60_cutsceneReq.text);
    }

    if (scene == 6) {
        D_8013C228_cmdSetCameraHandler = Cutscene_CmdSetCameraScaled_80138114;
    }

    if ((D_8013C2B4_inGameScenes[scene].flags >> 1) & 1) {
        mode |= 0x48;
        Cutscene_SetXAChannel_80136ED0(1);
    }

    Sound_SetCDVolume_80086320(-1);

    while (CdControlB(0xC, 0, 0) == 0) {
    }

    Cutscene_StreamStart_8013644C(((s32 (*)(s32, void *))CdIntToPos)(CdPosToInt((CdlLOC *)D_8013C2B4_inGameScenes[scene].cdFile) + 5, D_8013C2B4_inGameScenes[scene].cdFile), mode);

    if (Cutscene_StreamNext_80136E68((s32)&cmds, (s32)&header) != 0) {
        // two nested do/while(0): the loop depth weights x and buf for register allocation; needed for the byte match
        do { do { Cutscene_EndInGame_80137950(x, buf); } while (0); } while (0);
        return 1;
    }

    t24 = D_800EC060_roomGrid.fogScale;
    t28 = D_800EC060_roomGrid.fogStart;
    D_800EC060_roomGrid.fogScale = 0xF000;
    D_800EC060_roomGrid.fogStart = 0x1000;
    D_800EC060_roomGrid.modelFarZ = 0x4400;
    D_8013C510_inGameSavedDepthCue24 = t24;
    D_8013C514_inGameSavedDepthCue28 = t28;
    Cutscene_ClearScreens_80137AC4();
    D_8013C524_vsyncRate = 2;
    t = VSync(-1);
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
            Boss_Update_8005AD08();
        }

        Effects_Update_80069C4C();
        Effects_UpdatePools_8006AA58();
        Vram_AnimateTextures_80069258();

        if (p[1] == 0xFFFF) {
            break;
        }

        // the frame-limit exit jumps into the skip-button exit below; a separate
        // EndInGame call and return here changes the code, needed for the byte match
        if (D_8013C2C0_frameLimit != 0 && D_800EC410_game.frame >= D_8013C2C0_frameLimit) {
            goto fail;
        }

        StFreeRing(cmds);
        D_800EC410_game.frame++;

        while (Cutscene_StreamNext_80136E68((s32)&cmds, (s32)&header) != 0) {
        }

        if (flag) {
            n = cnt >> 1;
            flag = 0;
            cnt -= n * 2;

            do {
                StRingStatus(&freeSectors, &overSectors);

                if (overSectors >= 4) {
                    StFreeRing(cmds);

                    while (Cutscene_StreamNext_80136E68((s32)&cmds, (s32)&header) != 0) {
                    }
                }
            } while (--n);
        }

        DrawSync(0);
        n = t;
        VSync(D_8013C524_vsyncRate);
        PutDispEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx].disp);
        PutDrawEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx].draw);
        t = VSync(-1);
        cnt += t - n;
        if (cnt >= 3) {
            flag = 1;
        }

        DrawOTag(&D_800EC410_game.db[D_800EC410_game.bufIdx].ot[0xFFF]);
        Pad_Update_80013254(0);
        prev = pad;
        pad = (u16)D_800E53E0_pad.held | (D_800E53E0_pad.held2 << 16);
        if (prev != pad && (pad & 0x860)) {
fail:
            Cutscene_EndInGame_80137950(x, buf);
            return 1;
        }
    }

    DrawSync(0);
    VSync(D_8013C524_vsyncRate);
    PutDispEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx].disp);
    PutDrawEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx].draw);
    DrawOTag(&((DrawBuf *)((u8 *)&D_800EC410_game + D_800EC410_game.bufIdx * sizeof(DrawBuf)))->ot[0xFFF + 4]);
    D_800EC410_game.bufIdx ^= 1;
    Cutscene_EndInGame_80137950(x, buf);
    Gfx_SwapBuffers_8005DF78();
    return 0;
}

void Cutscene_SetLetterboxClip_801378D8(void) {
    UnkStruct800EC410 *p;

    SetDefDrawEnv(D_800EC420_gameDb, 0, 0x1E, 0x180, 0xC4);
    SetDefDrawEnv(D_800EC420_gameDb + 0x4078, 0, 0x11E, 0x180, 0xC4);
    p = (UnkStruct800EC410 *)(D_800EC420_gameDb - 0x10);
    p->drawOfsY = 0;
    p->drawOfsX = 0;
    ((UnkStruct800EC410 *)((u8 *)p + 0x4078))->drawOfsX = 0;
    ((UnkStruct800EC410 *)((u8 *)p + 0x4078))->drawOfsY = 0x100;
}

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

    SetGeomScreen(D_8013C4FC_savedGeomScreen);
    StUnSetRing();

    while (CdControl(9, 0, 0) == 0) {
    }

    Cutscene_FreeObjects_80139E2C();
    Mem_Sfree_8008C144(D_8013C218_ringBuf);
    Cutscene_EndRoomFixup_8005BC30();
    Gfx_InitBuffers_8005D00C();
    DrawSync(0);
    VSync(D_8013C524_vsyncRate);
    PutDispEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx].disp);
    PutDrawEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx].draw);
    D_800EC060_roomGrid.fogScale = D_8013C510_inGameSavedDepthCue24;
    D_800EC060_roomGrid.fogStart = D_8013C514_inGameSavedDepthCue28;
    D_800EC060_roomGrid.modelFarZ = (D_8013C514_inGameSavedDepthCue28 * 4) + 0x400;
}

void Cutscene_ClearScreens_80137AC4(void) {
    RECT rect;

    rect.x = 0;
    rect.y = 0;
    rect.w = 0x180;
    rect.h = 0x100;
    ClearImage(&rect, 0, 0, 0);
    DrawSync(0);
    rect.y = 0x100;
    ClearImage(&rect, 0, 0, 0);
    DrawSync(0);
    VSync(0);
}
