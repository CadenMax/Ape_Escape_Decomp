// title.c: the title screen (mode 3): NEW GAME / LOAD GAME and the debug option menu, 0x80136000-0x80137708,
// Title_Main_80136000 .. Title_DrawFade_801375DC in address order (9 functions). One of the developers' original
// files, recovered from the link layout: it opens the module, at its load address; it runs to the end of the
// module's code, where the data begins (build/tu-map/bns.tsv). Every object starts 16-aligned here, so only 2 of
// its function starts could begin an object unseen (16-aligned, no padding before them); the rodata order ties 1 of
// them to the functions before it and the other one shows nothing either way, so it is one file as far as the
// layout shows. The file name is ours: no string in the module names a source file. It builds in 2 parts
// (docs/build.md), because no single setting of this build reproduces the whole file: most of it with GCC 2.8.1 -O2
// -G0 and gas; Title_Main_80136000, Title_LoadModels_80136AC0: GCC 2.8.1 -O2 -G0 -mhard-float with gas.
#include "ctx.h"
#include "roomgrid.h"
#include "tag24.h"
#include "game.h"
#include "libgpu.h"
#include "pad.h"

#define PRESSED(m) ((D_800E53E0_pad.changed & D_800E53E0_pad.held) & (m))

typedef struct {
    u8 tag[3];
    u8 len;
    u32 tpage;
    u8 r, g, b, code;
    u32 xy;
    u16 uv;
    u16 clut;
    u32 wh;
} SprtT;

typedef struct {
    u8 tag[3], len;
    u32 mode;
    u8 r, g, b, code;
    s16 x, y;
    u8 u, v;
    u16 clut;
    u16 w, h;
} ModeSprite;

typedef struct {
    u16 start;                          // first frame of the animation
    s16 end;                            // last frame of the animation
} AnimEntry;

typedef struct {
    s8 pad0[0x14];
    MATRIX *boneMats;                   // MATRIX * per bone
    s8 pad18[0xC];
    s32 posX;                           // position
    s32 posY;                           // position
    s32 posZ;                           // position
    s8 pad30[0x2C];
    u16 animFrame;                      // current animation frame
    u16 anim;                           // current animation: index into animTable
    SVECTOR dir;                        // facing direction (Matrix_FromDirXZ_80014824)
    s8 pad68[0x8];
    u16 nextAnim;                       // animation switched to when the current one passes its end frame
    s8 pad72[2];
    AnimEntry *animTable;               // {start, end} frames per animation
    s8 pad78[0x10];
} Actor;

typedef struct {
    u8 pad0[4];
    u16 bone;                           // bone the model hangs on (D_800E9D20_boneMats index)
} Model;

typedef struct {
    Model *model;                       // rigid model header (GadgetModel.model)
    u8 pad4[0xC];
} Obj;

typedef struct Ent {
    u16 ofs;
    u16 pad;
} Ent;

typedef struct Hdr {
    u32 id;
    Ent e[7];
} Hdr;

typedef struct ObjA {
    u8 pad0[0x18];
    u32 *animData;                      // animation data (the object header name, include/player.h:14)
    u8 pad1C[0x40];
    s16 animFrame;                      // current animation frame
    s16 anim;                           // current animation: index into animTable
    s16 dirX;                           // facing direction (SVECTOR at 0x60, Matrix_FromDirXZ_80014824)
    s16 dirY;                           // facing direction (SVECTOR at 0x60, Matrix_FromDirXZ_80014824)
    s16 dirZ;                           // facing direction (SVECTOR at 0x60, Matrix_FromDirXZ_80014824)
    u8 pad66[0xA];
    s16 nextAnim;                       // animation switched to when the current one passes its end frame
    s16 unk72;
    u32 *animTable;                     // {start, end} frames per animation
    u8 pad78[0x10];
} ObjA;

typedef struct ObjB {
    u8 pad0[0x10];
} ObjB;

typedef struct ObjC {
    u8 pad0[0x1C];
    s32 rotOrMtx;                            // RoomModel.rotOrMtx (include/roommodel.h)
} ObjC;

typedef struct {
    u8 tag[3];
    u8 len;
    u32 tpage;
    u8 r, g, b, code;
    s16 x, y;
    u8 u, v;
    u16 clut;
    s16 w, h;
} TSprt;

typedef struct {
    u32 addr:24;
    u32 len:8;
} Tag;

typedef struct {
    u8 tag[3];
    u8 len;
    u8 r0, g0, b0, code;
    s16 x0, y0, w, h;
} Tile;

typedef struct {
    u8 tag[3];
    u8 len;
    u32 code;
} Mode;

extern Game D_800EC410_game;
extern u8 D_80137848_titleLoadList[];
extern s32 D_80137830_subState;
extern short D_80137838_fadeState;
extern short D_8013783A_fadeLevel;
extern s16 D_8013783C_idleTimer;
extern s32 D_800A8B38_demoPlaying;
extern ModeSprite *D_800EC414_gamePrim;
extern MATRIX D_800E7980_viewMatrix;
extern s16 D_800E798E_viewMatrixM21;
extern u32 D_80137868_groundScroll;
extern u8 D_80137980_groundModel[];
extern MATRIX D_800E7DC0_projVerts;
extern Actor D_80137870_actors[2];
extern Obj D_801379C0_attachModels[2];
extern MATRIX D_800E9D20_boneMats[];
extern MATRIX D_800F47F0_poseMats[];
extern s32 D_800F4670_cameraEye;
extern s32 D_800F4678_cameraAt;
extern s32 D_800EC3F0_cameraRot;
extern ObjC D_801378C0[];
extern Pad D_800E53E0_pad;
extern s32 D_8013786C_cursor;
extern s32 D_80137834_optionRow;
extern s32 D_800E55A0_padActionStickMode;
extern char D_80137778_strVibPow[];
extern char D_80137788_strOptionMenu[];
extern char D_801377A0_strActionStick[];
extern char D_801377B0_strFmtS[];
extern char D_801377B4_strSubjective[];
extern char D_801377C0_strObjective[];
extern char D_801377CC_strStereoType[];
extern char D_801377DC_strOff[];
extern char D_801377E0_strOn[];
extern char D_801377E4_strVibration[];
extern char D_801377F4_strVibrationTest[];
extern char D_80137808_strRemoteVib[];

extern void Gfx_InitBuffers_8005D00C(void);
extern void Game_ResetNewGame_8005CE24(void);
extern void SetGeomScreen(s32);
extern void ClearImage(void *, s32, s32, s32);
extern void DrawSync(s32);
extern void Load_StartList_80011194(void *);
extern s32 Load_Poll_800116C0(void);
extern void Cd_Manage_800125B8(void);
extern void VSync(s32);
extern void Effects_Init_80069560(void);
extern void Room_ApplyFog_80032418(void);
extern void Light_SetMode_80015D78(s32, s32, s32, s32);
extern void Pad_Update_80013254(s32);
extern void Gfx_SwapBuffers_8005DF78(void);
extern void DebugText_Reset_8008C470(void);
extern void Sound_FadeOutBGM_800876E4(void);
extern void PutDispEnv(void *);
extern void PutDrawEnv(void *);
extern void DrawOTag(void *);
extern void Sound_StopAndUnload_800870A8(s32);
extern void Game_ResetActors_80010B50(u16);
extern void Load_StartTable_80011104(s32, u16);
extern void SetRotMatrix(MATRIX *);
extern void SetTransMatrix(MATRIX *);
extern void RoomModel_ProjectTurned_800162B4(u8 *, u8 *);
extern void RoomModel_Draw_80017F1C(u32 *, u8 *, u8 *, s32);
extern s32 rsin(s32);
extern s32 rcos(s32);
extern void Camera_LookAt_80046690(void *, void *, void *, void *, s32);
extern void Matrix_FromDirXZ_80014824(SVECTOR *, MATRIX *);
extern void Model_PoseBones_800157A0(Actor *, s32);
extern void Model_ProjectVerts_80016A80(Actor *);
extern void Model_Draw_80017CF4(void *, MATRIX *, void *);
extern void Model_DrawWithClut_80017DB4(void *, MATRIX *, void *, s32);
extern void Shadow_Draw_8001F624(s32 *, s32, s32, s32);
extern void RotMatrixZYX(SVECTOR *, MATRIX *);
extern void CompMatrix(MATRIX *, MATRIX *, MATRIX *);
extern void Model_ProjectRigid_800161E0(Obj *, MATRIX *, MATRIX *);
extern void ApplyMatrixSV(MATRIX *, SVECTOR *, SVECTOR *);
extern void Effect_DrawGlow_8006AC50(SVECTOR *, s32, s32);
extern void Mem_Init_8008C0FC(void);
extern void Model_BindWide_80015B50(ObjA *, u32 *);
extern void Model_Bind_80015AE0(ObjA *, u32 *);
extern void Model_BindRigid_80015D30(ObjB *, u32 *);
extern void RoomModel_Bind_80015C54(ObjC *, u32 *);
extern void Sound_PlaySE_800878D0(s32);
extern void Sound_SetStereo_80087D3C(s32);
extern void Pad_Vibrate_8001418C(s32, s32, s32);
extern void DebugText_SetPosThunk_8008CD40(s32, s32);
extern void DebugText_PrintfForced_8008CCDC(char *, ...);
extern void Pad_DebugSticks_8005EF58(void);
extern void Pad_DebugGraph_8005ECCC(void);

static inline void addp(u32 *ot, void *p) { u32 t = getaddr24(ot); setaddr24m(ot, (u32)p << 8); setaddr24(p, t); }

void Title_DrawScene_8013674C(void);
void Title_LoadModels_80136AC0(Hdr *h0);
s32 Title_Update_80136C5C(void);
s32 Title_Menu_80136D00(void);
s32 Title_DebugOptionMenu_80136F6C(void);
s32 Title_Fade_801374FC(void);
s32 Title_DrawFade_801375DC(void);

// Title screen (game mode 3, module bns.009800): LOAD GAME / NEW GAME.
// Exits, checked in PCSX-Redux 2026-09-29 where marked (*):
//   -6  LOAD GAME   -> mode 0xE  (memory card screen, bns.00E000) (*)
//   -3  NEW GAME    -> mode 0x1A (opening cutscene, bns.000000), fades to white (*)
//   -9  idle for 0x709 loop passes (each is 2 VSyncs) -> mode 0x24 with the next
//       of 5 rooms 0x63..0x67 (the attract demo: a level plays itself under a
//       'DEMO' label, seen in PCSX-Redux, in-game tests round 14)
//   -4/-5/-8/-10 -> modes 6 / 5 (Sound Test) / 0x1B / 0x22, reachable only from
//       sub-states nothing in this module sets (debug leftovers).
//   -1/-2 -> modes 0xD / 0xB are never returned: Title_Update returns -1 only
//       when Title_Menu is negative (it always returns 0) and never returns -2.
s32 Title_Main_80136000(void) {
    RECT r;
    s32 ret;
    s32 idx;
    s32 v;
    s32 k;
    SprtT *p;
    u32 *ot;

    r.w = 0x180;
    r.x = 0;
    r.y = 0;
    r.h = 0x200;
    Gfx_InitBuffers_8005D00C();
    Game_ResetNewGame_8005CE24();
    SetGeomScreen(0x148);
    ClearImage(&r, 0xFF, 0xFF, 0xFF);
    DrawSync(0);
    D_800EC410_game.db[1].draw.isbg = 1;
    D_800EC410_game.db[0].draw.isbg = 1;
    D_800EC410_game.bufIdx = 0;
    Load_StartList_80011194(D_80137848_titleLoadList);

    while (Load_Poll_800116C0() >= 0) {
        Cd_Manage_800125B8();
        VSync(2);
    }

    Title_LoadModels_80136AC0((Hdr *)0x80154000);
    Effects_Init_80069560();
    D_800EC060_roomGrid.fogScale = 0xF000;
    D_800EC060_roomGrid.fogStart = 0x600;
    D_800EC060_roomGrid.modelFarZ = 0x4000;
    *(s32 *)&D_800EC060_roomGrid.fogColour = 0;
    Room_ApplyFog_80032418();
    Light_SetMode_80015D78(0, 0, 0, 0);
    D_80137830_subState = 0;
    D_8013783A_fadeLevel = 0x1E;
    D_8013783C_idleTimer = 0;
    D_80137838_fadeState = 0;
    D_800A8B38_demoPlaying = 0;

    while (1) {
        Pad_Update_80013254(2);
        Gfx_SwapBuffers_8005DF78();
        DebugText_Reset_8008C470();

        if (Title_Fade_801374FC() < 0) {
            break;
        }

        v = Title_Update_80136C5C();
        if (v < 0 && D_80137838_fadeState == 1) {
            ret = v;
            if (ret == -3) {
                D_80137838_fadeState = 3;
            } else {
                D_80137838_fadeState = 2;
            }
        }

        D_8013783C_idleTimer++;
        if (D_80137838_fadeState == 1 && D_8013783C_idleTimer >= 0x709) {
            ret = -9;
            D_80137838_fadeState = 2;
            Sound_FadeOutBGM_800876E4();
        }

        p = D_800EC410_game.prim;
        ot = D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
        p->len = 5;
        p->tpage = 0xE1000229;
        p->code = 0x65;
        p->xy = 0xD40040;
        p->wh = 0x100100;
        p->uv = 0x8000;
        p->clut = 0x3CB7;
        addPrim24m(ot, p);
        p++;
        p->len = 5;
        p->tpage = 0xE10002A9;
        p->code = 0x65;
        p->xy = 0x180040;
        p->wh = 0x800100;
        p->uv = 0;
        p->clut = 0x3F98;
        addPrim24m(ot, p);
        p++;
        D_800EC410_game.prim = p;
        Title_DrawScene_8013674C();
        DrawSync(0);
        VSync(2);
        idx = D_800EC410_game.bufIdx;
        D_800EC410_game.frame = D_800EC410_game.frame + 1;
        PutDispEnv(&D_800EC410_game.db[idx].disp);
        PutDrawEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx].draw);
        DrawOTag(&D_800EC410_game.db[D_800EC410_game.bufIdx].ot[0xFFF]);
    }

    DrawSync(0);
    VSync(0);
    Sound_StopAndUnload_800870A8(1);

    if (ret == -3) {
        ClearImage(&r, 0xFF, 0xFF, 0xFF);
    } else {
        ClearImage(&r, 0, 0, 0);
    }

    DrawSync(0);

    switch (ret) {
    case -1:
        D_800EC410_game.gameMode = 0xD;
        break;
    case -2:
        D_800EC410_game.gameMode = 0xB;
        break;
    case -3:
        D_800EC410_game.gameMode = 0x1A;
        D_800EC410_game.cutscene = 0;
        break;
    case -4:
        D_800EC410_game.gameMode = 6;
        break;
    case -5:
        D_800EC410_game.gameMode = 5;
        break;
    case -6:
        D_800EC410_game.gameMode = 0xE;
        break;
    case -8:
        D_800EC410_game.gameMode = 0x1B;
        break;
    case -9:
        k = D_800EC410_game.demoIdx + 1;
        k %= 5;
        D_800EC410_game.room = k + 0x63;
        D_800EC410_game.gameMode = 0x24;
        D_800EC410_game.demoIdx = k;
        Game_ResetActors_80010B50(D_800EC410_game.room);
        Load_StartTable_80011104(1, D_800EC410_game.room);

        while (Load_Poll_800116C0() == 0) {
            Cd_Manage_800125B8();
            VSync(2);
        }
        break;
    case -10:
        D_800EC410_game.gameMode = 0x22;
        break;
    }

    return 0;
}

// Scrolling ground: a 16x16 grid of the ground model in the y=0 plane, every
// tile's z moved by 0x40 per frame (wrapping at 0x400), plus one 384x128 sprite
// (the sky: the blue, cloudy band above the horizon, seen in PCSX-Redux, in-game tests round 14) at the back of the ordering table whose y follows the
// view matrix and whose u scrolls with the frame counter.
void Title_DrawBackground_8013654C(void) {
    SVECTOR *v;
    ModeSprite *p;
    s32 i;
    s32 j;
    s32 y;
    s16 t;

    v = (SVECTOR *)0x1F8003C8;
    SetRotMatrix(&D_800E7980_viewMatrix);
    SetTransMatrix(&D_800E7980_viewMatrix);
    D_80137868_groundScroll += 0x40;
    if (D_80137868_groundScroll > 0x400) {
        D_80137868_groundScroll -= 0x400;
    }

    for (j = 0; j < 16; j++) {
        for (i = 0; i < 16; i++) {
            v->vx = (i - 8) * 0x400;
            v->vy = 0;
            v->vz = D_80137868_groundScroll + (j + 0x38) * 0x400;
            RoomModel_ProjectTurned_800162B4(D_80137980_groundModel, ((u8 *)&D_800E7DC0_projVerts));
            RoomModel_Draw_80017F1C(D_800EC410_game.ot + 0x40, ((u8 *)&D_800E7DC0_projVerts), D_80137980_groundModel, 0);
        }
    }

    p = D_800EC414_gamePrim;
    y = 8 - (s16)(D_800E798E_viewMatrixM21 / 18);
    if (y >= -0x80) {
        if (y > 0) t = 0; else t = y;
    } else {
        t = -0x80;
    }

    {
        s32 c;
        c = *(u8 *)&D_800EC410_game.frame;
        p->len = 5;
        p->code = 0x65;
        p->clut = 0x3F58;
        p->mode = 0xE10002AC;
        *(s32 *)&p->x = t << 16;
        *(s32 *)&p->w = 0x800180;
        *(u16 *)&p->u = (0xFF - c) | 0x4000;
    }

    addp(D_800EC410_game.ot + 0xFFF, p);
    p++;
    D_800EC410_game.prim = p;
}

// Sways the camera, then animates and draws the title's two characters at
// z 0x200 and -0x200 (Spike with his net, and a monkey in a red siren helmet;
// seen in PCSX-Redux, in-game tests round 14), each with
// an attached rigid model and a shadow, a glow near the second one's pose
// matrix 6, and the background.
void Title_DrawScene_8013674C(void) {
    MATRIX m;
    SVECTOR r;
    SVECTOR v;
    Actor *a;

    a = D_80137870_actors;
    D_800EC410_game.cameraAt.vx = 0;
    D_800EC410_game.cameraAt.vy = -0xDA;
    D_800EC410_game.cameraAt.vz = 0;
    D_800EC410_game.cameraEye.vx = rsin(D_800EC410_game.frame << 3) / 5;
    D_800EC410_game.cameraEye.vy = (rsin(D_800EC410_game.frame << 2) >> 2) - 0x500;
    D_800EC410_game.cameraEye.vz = rcos(D_800EC410_game.frame << 3) / 5;
    Camera_LookAt_80046690(&D_800F4670_cameraEye, &D_800F4678_cameraAt, &D_800E7980_viewMatrix, &D_800EC3F0_cameraRot, 0);

    a->posX = 0;
    a->posY = 0;
    a->posZ = 0x200;
    Matrix_FromDirXZ_80014824(&a->dir, a->boneMats);
    a->animFrame++;
    if (a->animTable[a->anim].end < a->animFrame) {
        a->animFrame = a->animTable[(s16)a->nextAnim].start;
        a->anim = a->nextAnim;
    }

    Model_PoseBones_800157A0(a, 1);
    Model_ProjectVerts_80016A80(a);
    Model_Draw_80017CF4(D_800EC410_game.ot, &D_800E7DC0_projVerts, a);
    Shadow_Draw_8001F624(&a->posX, a->posY, 0x60, 0);
    a++;

    r.vx = 0x400;
    r.vy = 0x400;
    r.vz = 0;
    RotMatrixZYX(&r, &m);
    m.t[0] = 0;
    m.t[1] = 0;
    m.t[2] = 0;
    CompMatrix(&D_800E9D20_boneMats[D_801379C0_attachModels[0].model->bone], &m, &m);
    Model_ProjectRigid_800161E0(&D_801379C0_attachModels[0], &m, &D_800E7DC0_projVerts);
    Model_Draw_80017CF4(D_800EC410_game.ot, &D_800E7DC0_projVerts, &D_801379C0_attachModels[0]);

    a->posX = 0;
    a->posY = 0;
    a->posZ = -0x200;
    Matrix_FromDirXZ_80014824(&a->dir, a->boneMats);
    a->animFrame++;
    if (a->animTable[a->anim].end < a->animFrame) {
        a->animFrame = a->animTable[(s16)a->nextAnim].start;
        a->anim = a->nextAnim;
    }

    Model_PoseBones_800157A0(a, 3);
    Model_ProjectVerts_80016A80(a);
    Model_DrawWithClut_80017DB4(D_800EC410_game.ot, &D_800E7DC0_projVerts, a, 0x400);
    Model_ProjectRigid_800161E0(&D_801379C0_attachModels[1], &D_800E9D20_boneMats[D_801379C0_attachModels[1].model->bone], &D_800E7DC0_projVerts);
    Model_Draw_80017CF4(D_800EC410_game.ot, &D_800E7DC0_projVerts, &D_801379C0_attachModels[1]);
    Shadow_Draw_8001F624(&a->posX, a->posY, 0x40, 0);

    v.vx = 0;
    v.vy = 0x64;
    v.vz = 0;
    ApplyMatrixSV(&D_800F47F0_poseMats[6], &v, &v);
    v.vx += D_800F47F0_poseMats[6].t[0];
    v.vy += 0xDC + D_800F47F0_poseMats[6].t[1];
    v.vz += D_800F47F0_poseMats[6].t[2];
    Effect_DrawGlow_8006AC50(&v, 2, 1);
    Title_DrawBackground_8013654C();
}

// Sets up the title scene's models from the pack loaded at 0x80154000: two
// animated characters (D_80137870_actors) plus the extra models.
void Title_LoadModels_80136AC0(Hdr *h0) {
    Hdr *h = h0;
    ObjA *o;
    u32 *p;
    s32 i;

    Mem_Init_8008C0FC();

    for (i = 0; i < 4; i += 2) {
        o = &((ObjA *)&D_80137870_actors)[i >> 1];

        if (i == 0) {
            Model_BindWide_80015B50(o, (u32 *)h + h->e[0].ofs);
        } else {
            Model_Bind_80015AE0(o, (u32 *)h + h->e[i].ofs);
        }

        p = (u32 *)((&h->e[i])[1].ofs * 4 + (s32)h);
        o->animData = p + *p + 1;
        o->animTable = (u32 *)h + (&h->e[i])[1].ofs + 1;
        o->animFrame = 0;
        o->anim = 0;
        o->nextAnim = 0;
        o->unk72 = 0;
        o->dirX = 0;
        o->dirY = 0;
        o->dirZ = -0x1000;
    }

    for (i = 4; i < 6; i++) { // groundModel[4..5] (0x10 each) are D_801379C0_attachModels[0..1]
        Model_BindRigid_80015D30(&((ObjB *)&D_80137980_groundModel)[i], (u32 *)h + h->e[i].ofs);
    }

    for (i = 6; i < 7; i++) {
        RoomModel_Bind_80015C54(&D_801378C0[i], (u32 *)h + h->e[i].ofs);
        ((ObjC *)(((i - 6) << 5) + (u32)&D_801378C0[6]))->rotOrMtx = 0;
    }
}

// Dispatches on D_80137830_subState: 0 = the LOAD/NEW menu, 4 = the debug
// option menu, 1/2/5/6/8/9 return exit codes -3/-6/-4/-5/-8/-10 to Title_Main,
// 3 and 7 do nothing.
s32 Title_Update_80136C5C(void) {
    switch (D_80137830_subState) {
    case 0:
        if (Title_Menu_80136D00() < 0) return -1;
        break;
    case 1: return -3;
    case 2: return -6;
    case 4: Title_DebugOptionMenu_80136F6C(); return 0;
    case 5: return -4;
    case 6: return -5;
    case 8: return -8;
    case 9: return -10;
    case 3:
    case 7: break;
    }

    return 0;
}

// LOAD GAME / NEW GAME menu. D_8013786C_cursor: 0 = LOAD GAME, 1 = NEW GAME
// (checked at runtime). Up/Down move and reset the idle timer; Circle, Cross or
// Start confirm. Input is read only once the fade-in is done (fade state 1) and
// only while game.libCryptFailed is 0.
s32 Title_Menu_80136D00(void) {
    TSprt *p;
    u32 *ot;
    s32 sel;
    s32 btn;
    Game *g;
    u32 m;

    g = &D_800EC410_game;
    m = (g->frame >> 2) % 3;
    p = g->prim;
    ot = g->ot;
    p->len = 5;
    p->tpage = 0xE100023A;
    p->code = 0x65;
    p->y = D_8013786C_cursor * 24 + (m + 0x80);
    p->x = 0x7C;
    *(u32 *)&p->u = 0x7DEBA0A0;
    p->w = 0x20;
    p->h = 0x20;
    {
        u32 t = getaddr24(ot);
        setaddr24m(ot, (u32)p << 8);
        setaddr24(p, t);
    }

    p++;
    p->len = 5;
    p->code = 0x65;
    p->tpage = 0xE100022B;
    p->x = 0x90;
    p->w = 0x60;
    *(u16 *)&p->u = 0x20A0;
    p->h = 0x20;
    p->y = 0x98;
    p->clut = D_8013786C_cursor == 0 ? 0x3E2F : 0x3E6F;
    {
        u32 t = getaddr24(ot);
        setaddr24m(ot, (u32)p << 8);
        setaddr24(p, t);
    }

    p++;
    p->len = 5;
    p->code = 0x65;
    *(u16 *)&p->u = 0xA0;
    p->tpage = 0xE100022B;
    p->x = 0x90;
    p->y = 0xA8;
    p->w = 0x60;
    p->h = 0x20;
    p->clut = D_8013786C_cursor == 0 ? 0x3E6F : 0x3E2F;
    {
        u32 t = getaddr24(ot);
        setaddr24m(ot, (u32)p << 8);
        setaddr24(p, t);
    }

    p++;
    sel = D_80137838_fadeState;
    g->prim = p;

    if (sel == 1) {
        if ((u16)g->libCryptFailed != 0) {
            return 0;
        }

        btn = D_800E53E0_pad.changed & D_800E53E0_pad.held;
        if (btn & 0x860) {
            Sound_PlaySE_800878D0(2);

            if (D_8013786C_cursor == 0) {
                D_80137830_subState = 2;
            } else if (D_8013786C_cursor == sel) {
                D_80137830_subState = sel;
            }
        } else if (btn & 0x1000) {
            Sound_PlaySE_800878D0(0);

            if (--D_8013786C_cursor < 0) {
                D_8013786C_cursor = sel;
            }

            D_8013783C_idleTimer = 0;
        } else if (btn & 0x4000) {
            Sound_PlaySE_800878D0(0);

            if (++D_8013786C_cursor >= 2) {
                D_8013786C_cursor = 0;
            }

            D_8013783C_idleTimer = 0;
        }
    }

    return 0;
}

// "--- OPTION MENU ---" debug page printed with main's debug font: Action Stick
// (Subjective/Objective), Stereo Type, VIBRATION, Vibration TEST (prints
// "VibPow"), Remote VIB. Sub-state 4, which nothing in this module sets.
s32 Title_DebugOptionMenu_80136F6C(void) {
    s32 s;

    if (PRESSED(0x900)) {
        Sound_PlaySE_800878D0(2);
        D_80137830_subState = 0;
        return 0;
    }

    if (PRESSED(0x1000)) {
        Sound_PlaySE_800878D0(0);
        D_80137834_optionRow--;
    }

    if (PRESSED(0x4000)) {
        Sound_PlaySE_800878D0(0);
        D_80137834_optionRow++;
    }

    D_80137834_optionRow = (D_80137834_optionRow + 5) % 5;
    switch (D_80137834_optionRow) {
    case 0:
        if (PRESSED(0xA000)) {
            Sound_PlaySE_800878D0(1);

            if (D_800E53E0_pad.actionStickMode == 0) {
                D_800E53E0_pad.actionStickMode = 1;
            } else {
                D_800E53E0_pad.actionStickMode = 0;
            }
        }
        break;
    case 1:
        if (PRESSED(0xA000)) {
            Sound_PlaySE_800878D0(1);
            D_800EC410_game.stereo ^= 1;
            Sound_SetStereo_80087D3C(D_800EC410_game.stereo);
        }
        break;
    case 2:
        if (PRESSED(0x8000)) {
            Sound_PlaySE_800878D0(1);
            D_800EC410_game.vibration = !D_800EC410_game.vibration;
        }

        if (PRESSED(0x2000)) {
            Sound_PlaySE_800878D0(1);
            D_800EC410_game.vibration = !D_800EC410_game.vibration;
        }
        break;
    case 3:
        if (D_800E53E0_pad.samples[D_800E53E0_pad.head].b[3] >= 0x29) {
            Pad_Vibrate_8001418C(0, 1, 2);
        }

        if (D_800EC410_game.vibration != 0) {
            s = D_800E53E0_pad.samples[D_800E53E0_pad.head].b[1];
            if (s >= 11) {
                Pad_Vibrate_8001418C(1, s * 2, 2);
                DebugText_SetPosThunk_8008CD40(200, 200);
                DebugText_PrintfForced_8008CCDC(D_80137778_strVibPow, s * 2);
            }
        }
        break;
    case 4:
        if (PRESSED(0xA000)) {
            Sound_PlaySE_800878D0(1);
            D_800EC410_game.remoteVib ^= 1;
        }
        break;
    }

    DebugText_SetPosThunk_8008CD40(100, 0x3C);
    DebugText_PrintfForced_8008CCDC(D_80137788_strOptionMenu);
    DebugText_SetPosThunk_8008CD40(100, 0x5A);
    DebugText_PrintfForced_8008CCDC(D_801377A0_strActionStick, D_80137834_optionRow == 0 ? 0x3E : 0x20);
    DebugText_SetPosThunk_8008CD40(0xFA, 0x5A);
    DebugText_PrintfForced_8008CCDC(D_801377B0_strFmtS, D_800E55A0_padActionStickMode ? D_801377B4_strSubjective : D_801377C0_strObjective);
    DebugText_SetPosThunk_8008CD40(100, 0x69);
    DebugText_PrintfForced_8008CCDC(D_801377CC_strStereoType, D_80137834_optionRow == 1 ? 0x3E : 0x20);
    DebugText_SetPosThunk_8008CD40(0xFA, 0x69);

    if (D_800EC410_game.stereo == 0) {
        DebugText_PrintfForced_8008CCDC(D_801377DC_strOff);
    } else {
        DebugText_PrintfForced_8008CCDC(D_801377E0_strOn);
    }

    DebugText_SetPosThunk_8008CD40(100, 0x78);
    DebugText_PrintfForced_8008CCDC(D_801377E4_strVibration, D_80137834_optionRow == 2 ? 0x3E : 0x20);
    DebugText_SetPosThunk_8008CD40(0xFA, 0x78);

    if (D_800EC410_game.vibration) {
        DebugText_PrintfForced_8008CCDC(D_801377E0_strOn);
    } else {
        DebugText_PrintfForced_8008CCDC(D_801377DC_strOff);
    }

    DebugText_SetPosThunk_8008CD40(100, 0x87);
    DebugText_PrintfForced_8008CCDC(D_801377F4_strVibrationTest, D_80137834_optionRow == 3 ? 0x3E : 0x20);
    DebugText_SetPosThunk_8008CD40(0xFA, 0x87);
    DebugText_SetPosThunk_8008CD40(100, 0x96);
    DebugText_PrintfForced_8008CCDC(D_80137808_strRemoteVib, D_80137834_optionRow == 4 ? 0x3E : 0x20);
    DebugText_SetPosThunk_8008CD40(0xFA, 0x96);

    if (D_800EC410_game.remoteVib) {
        DebugText_PrintfForced_8008CCDC(D_801377E0_strOn);
    } else {
        DebugText_PrintfForced_8008CCDC(D_801377DC_strOff);
    }

    Pad_DebugSticks_8005EF58();
    Pad_DebugGraph_8005ECCC();
    return 0;
}

// Fade state machine, D_80137838_fadeState: 0 fading in (level 30 -> 0), 1 idle,
// 2 fading out to black, 3 fading out to white; returns -1 once a fade-out
// reaches 31.
s32 Title_Fade_801374FC(void) {
    switch (D_80137838_fadeState) {
    case 0:
        Title_DrawFade_801375DC();
        D_8013783A_fadeLevel--;
        if (D_8013783A_fadeLevel < 0) {
            D_80137838_fadeState = 1;
            D_8013783A_fadeLevel = 0;
        }
        break;
    case 1:
        break;
    case 2:
    case 3:
        Title_DrawFade_801375DC();
        D_8013783A_fadeLevel++;
        if (D_8013783A_fadeLevel >= 0x1F) {
            D_80137838_fadeState = 1;
            D_8013783A_fadeLevel = 0;
            return -1;
        }
        break;
    }

    return 0;
}

// Full-screen tile with intensity fadeLevel * 255 / 30, blended additively
// (white) in fade states 0 and 3 and subtractively (black) otherwise.
s32 Title_DrawFade_801375DC(void) {
    u8 *prim = D_800EC410_game.prim;
    s32 c = D_8013783A_fadeLevel * 255 / 30;

    ((Tile *)prim)->len = 3;
    ((Tile *)prim)->code = 0x62;
    ((Tile *)prim)->w = 0x180;
    ((Tile *)prim)->x0 = 0;
    ((Tile *)prim)->y0 = 0;
    ((Tile *)prim)->h = 0x100;
    ((Tile *)prim)->r0 = ((Tile *)prim)->g0 = ((Tile *)prim)->b0 = c;
    {
        Tag *ot = (Tag *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
        u32 t = getaddr24(ot);
        setaddr24(ot, (u32)prim << 8);
        setaddr24(prim, t);
    }

    prim += 0x10;

    if (D_80137838_fadeState == 0 || D_80137838_fadeState == 3) {
        ((Mode *)prim)->len = 1;
        ((Mode *)prim)->code = 0xE1000220;
    } else {
        ((Mode *)prim)->len = 1;
        ((Mode *)prim)->code = 0xE1000240;
    }

    {
        Tag *ot = (Tag *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
        u32 t = getaddr24(ot);
        setaddr24(ot, (u32)prim << 8);
        setaddr24(prim, t);
    }

    prim += 8;
    D_800EC410_game.prim = prim;
    return 0;
}
