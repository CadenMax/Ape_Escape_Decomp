// cutscene_viewer.c: the debug cutscene viewer: a 12-row menu that plays in-stage cutscenes, 0x80146000-0x80146754,
// CutsceneViewer_Main_80146000 .. CutsceneViewer_DrawText_8014666C in address order (5 functions). One of the
// developers' original files, recovered from the link layout: it opens the overlay, at its load address; it runs to
// the end of the overlay's code, where the data begins (build/tu-map/bns.tsv). Every object starts 16-aligned here,
// so only 2 of its function starts could begin an object unseen (16-aligned, no padding before them); none of them
// shows anything either way, so it is one file as far as the layout shows. The file name is ours: no string in the
// overlay names a source file. It builds in 2 parts (docs/build.md), because no single setting of this build
// reproduces the whole file: most of it with GCC 2.8.1 -O2 -G0 and gas; CutsceneViewer_Menu_8014607C: GCC 2.8.1 -O2
// -G0 -mhard-float with maspsx.
// These functions are declared below with the call types this file's shipped code needs, not from their headers.
#define DECLARES_Cutscene_Request_8009B890
#define DECLARES_PutDispEnv
#define DECLARES_PutDrawEnv
#define DECLARES_ClearImage
#define DECLARES_SetDrawTPage
#include "ctx.h"
#include "game.h"
#include "pad.h"
#include "tag24.h"
#include "libgpu.h"
#include "ottag.h"
#include "sound.h"
#include "cd.h"
#include "libetc.h"
#include "room.h"

// Declared as taking scene as s32 (the definition takes u8): the shipped code in this file needs it.
void Cutscene_Request_8009B890(s32 scene);

// Declared as returning void and taking env as void * (Sony's declaration in libgpu.h: DISPENV *PutDispEnv(DISPENV
// *env)): the shipped code in this file needs it.
extern void PutDispEnv(void *);

// Declared as returning void and taking env as void * (Sony's declaration in libgpu.h: DRAWENV *PutDrawEnv(DRAWENV
// *env)): the shipped code in this file needs it.
extern void PutDrawEnv(void *);

// Declared as returning void and taking rect as void *, r as s32, g as s32 and b as s32 (Sony's declaration in
// libgpu.h: int ClearImage(RECT *rect, u8 r, u8 g, u8 b)): the shipped code in this file needs it.
extern void ClearImage(void *, s32, s32, s32);

// Declared as taking p as u8 * (Sony's declaration in libgpu.h: void SetDrawTPage(DR_TPAGE *p, int dfe, int dtd, int
// tpage)): the shipped code in this file needs it.
extern void SetDrawTPage(u8 *, s32, s32, s32);

typedef struct {
    s32 room;                           // room id for Room_Enter_80031B80
    s32 scene;                          // in-stage cutscene id for the setter Cutscene_Request_8009B890
    s32 loadList;                       // file list for Load_StartList_80011194
} Entry;

s32 CutsceneViewer_Menu_8014607C(void);
s32 CutsceneViewer_MenuUpdate_80146230(void);
s32 CutsceneViewer_Play_80146500(void);
void CutsceneViewer_DrawText_8014666C(u8 *str, s32 x, s32 y, s32 clutY);

// Data only this file uses. It lives in the image's disassembly: the game's data is not decompiled yet.
extern s32 D_80146770_state;
extern Bytes8 D_80146760_clearRect;
extern s32 D_80146774_cursor;
extern u8 D_80146908_title[];
extern u8 D_80146910_rowNames[][16];
extern Entry D_80146878_entries[];
extern u8 D_801469D0_glyphWidths[];

// In-stage cutscene viewer menu: 12 entries of {room, scene, load list} (CutsceneViewer_Play_80146500). No game mode is known to load this overlay.
s32 CutsceneViewer_Main_80146000(void) {
    D_80146770_state = 0;

    while (1) {
        switch (D_80146770_state) {
        case 0:
            if (CutsceneViewer_Menu_8014607C() < 0) {
                return 0;
            }
            break;
        case 1:
            CutsceneViewer_Play_80146500();
            break;
        }
    }
}

s32 CutsceneViewer_Menu_8014607C(void) {
    Bytes8 rect;
    s32 ret;
    s32 idx;
    s32 i;
    DrawBuffer *p;

    rect = D_80146760_clearRect;
    Gfx_InitBuffers_8005D00C();
    ResetGraph(1);
    ClearImage(&rect, 0, 0, 0x7F);
    DrawSync(0);

    D_800EC410_game.db[1].draw.isbg = 1;
    D_800EC410_game.db[0].draw.isbg = 1;
    // i = 0 / i = 1 and &db[i], not &db[0] / &db[1]: the constant index changes the code; needed for the byte match
    i = 0;
    p = &D_800EC410_game.db[i];
    p->draw.r0 = 0;
    p->draw.g0 = 0;
    p->draw.b0 = 0x7F;
    i = 1;
    p = &D_800EC410_game.db[i];
    p->draw.r0 = 0;
    p->draw.g0 = 0;
    p->draw.b0 = 0x7F;

    D_800EC410_game.bufIdx = 0;
    D_80146774_cursor = 0;

    while (1) {
        Pad_Update_80013254(0);
        Gfx_SwapBuffers_8005DF78();
        ret = CutsceneViewer_MenuUpdate_80146230();
        if (ret != 0) {
            break;
        }

        DrawSync(0);
        VSync(0);
        idx = D_800EC410_game.bufIdx;
        D_800EC410_game.frame = D_800EC410_game.frame + 1;
        PutDispEnv(&D_800EC410_game.db[idx].disp);
        PutDrawEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx]);
        DrawOTag(&D_800EC410_game.db[D_800EC410_game.bufIdx].ot[0xFFF]);
        Cd_Manage_800125B8();
    }

    if (ret < 0) {
        return -1;
    }

    return 0;
}

s32 CutsceneViewer_MenuUpdate_80146230(void) {
    u32 t;
    s32 i;
    OtBuf *buf;
    u32 *ot;

    t = D_800E53E0_pad.changed & D_800E53E0_pad.held;
    if (t & (PAD_CIRCLE | PAD_CROSS | PAD_START)) {
        Sound_PlaySE_800878D0(2);
        D_80146770_state = 1;
        return 1;
    }

    if (t & PAD_SELECT) {
        return -1;
    }

    if (t & PAD_UP) {
        Sound_PlaySE_800878D0(0);

        if (--D_80146774_cursor < 0) {
            D_80146774_cursor = 0xB;
        }
    }

    if ((D_800E53E0_pad.changed & D_800E53E0_pad.held) & PAD_DOWN) {
        Sound_PlaySE_800878D0(0);

        if (++D_80146774_cursor >= 0xC) {
            D_80146774_cursor = 0;
        }
    }

    CutsceneViewer_DrawText_8014666C(D_80146908_title, 0xA0, 0x28, 0);

    for (i = 0; i < 12; i++) {
        CutsceneViewer_DrawText_8014666C(D_80146910_rowNames[i], 0x6E, i * 20 + 0x46, 1);
    }

    setlen(D_800EC410_game.prim, 8);
    ((POLY_G4 *)D_800EC410_game.prim)->code = GPU_CODE_POLY_G4;
    ((POLY_G4 *)D_800EC410_game.prim)->code |= 2;
    ((POLY_G4 *)D_800EC410_game.prim)->x0 = 0x6E;
    ((POLY_G4 *)D_800EC410_game.prim)->y0 = D_80146774_cursor * 20 + 0x46;
    ((POLY_G4 *)D_800EC410_game.prim)->x1 = 0x104;
    ((POLY_G4 *)D_800EC410_game.prim)->y1 = D_80146774_cursor * 20 + 0x46;
    ((POLY_G4 *)D_800EC410_game.prim)->x2 = 0x6E;
    ((POLY_G4 *)D_800EC410_game.prim)->y2 = D_80146774_cursor * 20 + 0x56;
    ((POLY_G4 *)D_800EC410_game.prim)->x3 = 0x104;
    ((POLY_G4 *)D_800EC410_game.prim)->y3 = D_80146774_cursor * 20 + 0x56;
    ((POLY_G4 *)D_800EC410_game.prim)->r0 = 0xF5;
    ((POLY_G4 *)D_800EC410_game.prim)->g0 = 0xDC;
    ((POLY_G4 *)D_800EC410_game.prim)->b0 = 0xC8;
    ((POLY_G4 *)D_800EC410_game.prim)->r1 = 0xE6;
    ((POLY_G4 *)D_800EC410_game.prim)->g1 = 0x46;
    ((POLY_G4 *)D_800EC410_game.prim)->b1 = 0x28;
    ((POLY_G4 *)D_800EC410_game.prim)->r2 = 0xC4;
    ((POLY_G4 *)D_800EC410_game.prim)->g2 = 0x46;
    ((POLY_G4 *)D_800EC410_game.prim)->b2 = 0x3C;
    ((POLY_G4 *)D_800EC410_game.prim)->r3 = 0x5F;
    ((POLY_G4 *)D_800EC410_game.prim)->g3 = 0xA;
    ((POLY_G4 *)D_800EC410_game.prim)->b3 = 8;
    buf = (OtBuf *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
    ot = buf->ot;
    addPrim24(ot, D_800EC410_game.prim);
    D_800EC410_game.prim = (POLY_G4 *)D_800EC410_game.prim + 1;
    return 0;
}

s32 CutsceneViewer_Play_80146500(void) {
    s32 t;
    u8 *p1;
    u8 *p2;
    u8 *p3;

    Load_StartList_80011194((LoadEntry *)D_80146878_entries[D_80146774_cursor].loadList);

    while (Load_Poll_800116C0() >= 0) {
        Cd_Manage_800125B8();
    }

    Gfx_ResetScreen_8005BF10();
    Room_Enter_80031B80(D_80146878_entries[D_80146774_cursor].room, 0);
    Cutscene_Request_8009B890(D_80146878_entries[D_80146774_cursor].scene);

    while (1) {
        Pad_Update_80013254(1);
        Cutscene_UpdateInGame_8009B8DC();
        D_800EC410_game.frame++;
        Gfx_SwapBuffers_8005DF78();

        if (Cutscene_IsActive_8009B880() == 0) {
            break;
        }

        Cd_Manage_800125B8();
        DrawSync(0);
        t = D_800EC410_game.bufIdx * sizeof(DrawBuffer);
        p1 = (u8 *)&D_800EC410_game + offsetof(Game, db);
        p2 = (u8 *)&D_800EC410_game + offsetof(Game, db[0].disp);
        p3 = (u8 *)&D_800EC410_game + offsetof(Game, db[0].otTerm);
        Gfx_QueueFlip_8005DF10((void *)(t + p1), (void *)(t + p2), &D_800EC410_game.ot[0xFFF], (void *)(t + p3));
    }

    D_80146770_state = 0;
    return 0;
}

void CutsceneViewer_DrawText_8014666C(u8 *str, s32 x, s32 y, s32 clutY) {
    u8 *prim = D_800EC410_game.prim;
    u32 *ot = D_800EC410_game.ot;
    SPRT_16 *sprt;
    u8 c;

    for (c = *str; c != 0; c = *str) {
        sprt = (SPRT_16 *)prim;
        setlen(sprt, 3);
        sprt->code = (GPU_CODE_SPRT_16 | GPU_CODE_SHADE_TEX);
        sprt->x0 = x;
        sprt->y0 = y;
        sprt->u0 = (c & 0xF) << 4;
        sprt->v0 = c & 0xF0;
        sprt->clut = ((clutY + 0x100) << 6) | 0x1B;
        addPrim24(ot, prim);
        prim += sizeof(SPRT_16);
        str++;
        x += D_801469D0_glyphWidths[c];
    }

    SetDrawTPage(prim, 0, 1, 0x16);
    addPrim24(ot, prim);
    // a DR_TPAGE is 8 bytes, but the cursor steps 0x10, the same sizeof(SPRT_16) step as the loop above (the
    // bytes give only the 0x10)
    prim += sizeof(SPRT_16);
    D_800EC410_game.prim = prim;
}
