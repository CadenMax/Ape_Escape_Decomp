// cutscene_viewer.c: the debug cutscene viewer: a 12-row menu that plays in-stage cutscenes, 0x80146000-0x80146754,
// CutsceneViewer_Main_80146000 .. CutsceneViewer_DrawText_8014666C in address order (5 functions). One of the
// developers' original files, recovered from the link layout: it opens the module, at its load address; it runs to
// the end of the module's code, where the data begins (build/tu-map/bns.tsv). Every object starts 16-aligned here,
// so only 2 of its function starts could begin an object unseen (16-aligned, no padding before them); none of them
// shows anything either way, so it is one file as far as the layout shows. The file name is ours: no string in the
// module names a source file. It builds in 2 parts (docs/build.md), because no single setting of this build
// reproduces the whole file: most of it with GCC 2.8.1 -O2 -G0 and gas; CutsceneViewer_Menu_8014607C: GCC 2.8.1 -O2
// -G0 -mhard-float with maspsx.
#include "ctx.h"
#include "game.h"
#include "pad.h"
#include "tag24.h"

typedef struct Unk8 {
    u8 b[8];
} Unk8;

typedef struct {
    u8 tag[3], len;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 r1, g1, b1, p1;
    s16 x1, y1;
    u8 r2, g2, b2, p2;
    s16 x2, y2;
    u8 r3, g3, b3, p3;
    s16 x3, y3;
} PolyG4;

typedef struct {
    u32 ot[4096];
    u8 pad[0x78];
} DrawBuf;

typedef struct {
    s32 room;                           // room id for Room_Enter_80031B80
    s32 scene;                          // in-stage cutscene id for the setter Cutscene_Request_8009B890
    s32 loadList;                       // file list for Load_StartList_80011194
} Entry;

typedef struct {
    u32 addr:24;
    u32 len:8;
} Tag;

typedef struct {
    u8 tag[3];
    u8 len;
    u8 r0;
    u8 g0;
    u8 b0;
    u8 code;
    s16 x0;
    s16 y0;
    u8 u0;
    u8 v0;
    u16 clut;
} Sprt8;

extern s32 D_80146770_state;
extern Game D_800EC410_game;
extern Unk8 D_80146760_clearRect;
extern s32 D_80146774_cursor;
extern Pad D_800E53E0_pad;
extern u8 D_80146908_title[];
extern u8 D_80146910_rowNames[][16];
extern Entry D_80146878_entries[];
extern u8 D_801469D0_glyphWidths[];

extern void Gfx_InitBuffers_8005D00C(void);
extern void ResetGraph(s32);
extern void Pad_Update_80013254(s32);
extern void Gfx_SwapBuffers_8005DF78(void);
extern void Cd_Manage_800125B8(void);
extern void DrawSync(s32);
extern void VSync(s32);
extern void PutDispEnv(void *);
extern void PutDrawEnv(void *);
extern void DrawOTag(void *);
extern void ClearImage(void *, s32, s32, s32);
extern void Sound_PlaySE_800878D0(s32);
extern void Load_StartList_80011194(s32);
extern s32 Load_Poll_800116C0(void);
extern void Gfx_ResetScreen_8005BF10(void);
extern void Room_Enter_80031B80(s32, s32);
extern void Cutscene_Request_8009B890(s32);
extern void Cutscene_UpdateInGame_8009B8DC(void);
extern s32 Cutscene_IsActive_8009B880(void);
extern void Gfx_QueueFlip_8005DF10(void *, void *, s32, void *);
extern void SetDrawTPage(u8 *, s32, s32, s32);

s32 CutsceneViewer_Menu_8014607C(void);
s32 CutsceneViewer_MenuUpdate_80146230(void);
s32 CutsceneViewer_Play_80146500(void);
void CutsceneViewer_DrawText_8014666C(u8 *str, s32 x, s32 y, s32 clutY);

// In-stage cutscene viewer menu: 12 entries of {room, scene, load list} (CutsceneViewer_Play_80146500). No game mode is known to load this module.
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
    Unk8 rect;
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
    DrawBuf *buf;
    u32 *ot;

    t = D_800E53E0_pad.changed & D_800E53E0_pad.held;
    if (t & 0x860) {
        Sound_PlaySE_800878D0(2);
        D_80146770_state = 1;
        return 1;
    }

    if (t & 0x100) {
        return -1;
    }

    if (t & 0x1000) {
        Sound_PlaySE_800878D0(0);

        if (--D_80146774_cursor < 0) {
            D_80146774_cursor = 0xB;
        }
    }

    if ((D_800E53E0_pad.changed & D_800E53E0_pad.held) & 0x4000) {
        Sound_PlaySE_800878D0(0);

        if (++D_80146774_cursor >= 0xC) {
            D_80146774_cursor = 0;
        }
    }

    CutsceneViewer_DrawText_8014666C(D_80146908_title, 0xA0, 0x28, 0);

    for (i = 0; i < 12; i++) {
        CutsceneViewer_DrawText_8014666C(D_80146910_rowNames[i], 0x6E, i * 20 + 0x46, 1);
    }

    ((PolyG4 *)D_800EC410_game.prim)->len = 8;
    ((PolyG4 *)D_800EC410_game.prim)->code = 0x38;
    ((PolyG4 *)D_800EC410_game.prim)->code |= 2;
    ((PolyG4 *)D_800EC410_game.prim)->x0 = 0x6E;
    ((PolyG4 *)D_800EC410_game.prim)->y0 = D_80146774_cursor * 20 + 0x46;
    ((PolyG4 *)D_800EC410_game.prim)->x1 = 0x104;
    ((PolyG4 *)D_800EC410_game.prim)->y1 = D_80146774_cursor * 20 + 0x46;
    ((PolyG4 *)D_800EC410_game.prim)->x2 = 0x6E;
    ((PolyG4 *)D_800EC410_game.prim)->y2 = D_80146774_cursor * 20 + 0x56;
    ((PolyG4 *)D_800EC410_game.prim)->x3 = 0x104;
    ((PolyG4 *)D_800EC410_game.prim)->y3 = D_80146774_cursor * 20 + 0x56;
    ((PolyG4 *)D_800EC410_game.prim)->r0 = 0xF5;
    ((PolyG4 *)D_800EC410_game.prim)->g0 = 0xDC;
    ((PolyG4 *)D_800EC410_game.prim)->b0 = 0xC8;
    ((PolyG4 *)D_800EC410_game.prim)->r1 = 0xE6;
    ((PolyG4 *)D_800EC410_game.prim)->g1 = 0x46;
    ((PolyG4 *)D_800EC410_game.prim)->b1 = 0x28;
    ((PolyG4 *)D_800EC410_game.prim)->r2 = 0xC4;
    ((PolyG4 *)D_800EC410_game.prim)->g2 = 0x46;
    ((PolyG4 *)D_800EC410_game.prim)->b2 = 0x3C;
    ((PolyG4 *)D_800EC410_game.prim)->r3 = 0x5F;
    ((PolyG4 *)D_800EC410_game.prim)->g3 = 0xA;
    ((PolyG4 *)D_800EC410_game.prim)->b3 = 8;
    buf = (DrawBuf *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
    ot = buf->ot;
    addPrim24(ot, D_800EC410_game.prim);
    D_800EC410_game.prim = (PolyG4 *)D_800EC410_game.prim + 1;
    return 0;
}

s32 CutsceneViewer_Play_80146500(void) {
    s32 t;
    u8 *p1;
    u8 *p2;
    u8 *p3;

    Load_StartList_80011194(D_80146878_entries[D_80146774_cursor].loadList);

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
        t = D_800EC410_game.bufIdx * 0x4078;
        p1 = (u8 *)&D_800EC410_game + 0x10;
        p2 = (u8 *)&D_800EC410_game + 0x6C;
        p3 = (u8 *)&D_800EC410_game + 0x4080;
        Gfx_QueueFlip_8005DF10(t + p1, t + p2, (s32)D_800EC410_game.ot + 0x3FFC, t + p3);
    }

    D_80146770_state = 0;
    return 0;
}

void CutsceneViewer_DrawText_8014666C(u8 *str, s32 x, s32 y, s32 clutY) {
    u8 *prim = D_800EC410_game.prim;
    Tag *ot = (Tag *)D_800EC410_game.ot;
    Sprt8 *sprt;
    u8 c;

    for (c = *str; c != 0; c = *str) {
        sprt = (Sprt8 *)prim;
        sprt->len = 3;
        sprt->code = 0x7D;
        sprt->x0 = x;
        sprt->y0 = y;
        sprt->u0 = (c & 0xF) << 4;
        sprt->v0 = c & 0xF0;
        sprt->clut = ((clutY + 0x100) << 6) | 0x1B;
        addPrim24(ot, prim);
        prim += 0x10;
        str++;
        x += D_801469D0_glyphWidths[c];
    }

    SetDrawTPage(prim, 0, 1, 0x16);
    addPrim24(ot, prim);
    prim += 0x10;
    D_800EC410_game.prim = prim;
}
