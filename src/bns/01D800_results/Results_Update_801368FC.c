#include "ctx.h"
#include "textcursor.h"
#include "pad.h"
#include "game.h"
#include "roommodel.h"

typedef struct {
    u16 off;
    u16 x;
} Ent;

typedef struct {
    s32 n;
    Ent ent[1];
} Table;

typedef struct {
    u16 model;                          // index into Game.modelTable
    u16 rot;                            // placement rotation, stored in RoomModel.rotOrMtx
    u16 x;                              // placement x
    u16 y;                              // placement y
    u16 z;                              // placement z
    u16 unkA;
} Rec;


typedef struct {
    u32 addr : 24;
    u32 len : 8;
} Tag;

typedef struct {
    u32 ot[0x1000];
    u8 pad[0x78];
} DrawBuf;

typedef struct {
    u8 tag[3];
    u8 len;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad1;
    s16 x3, y3;
    u8 u3, v3;
    u16 pad2;
} PolyFT4;

typedef struct {
    u8 tag[3];
    u8 len;
    u8 r0, g0, b0, code;
    s16 x, y;
    s16 w, h;
} Tile;

typedef struct {
    u8 pad0[0x18];
    void *animData;                     // animation data (after the anim table)
    u8 pad1C[0x5C - 0x1C];
    s16 animFrame;                      // current animation frame
    s16 anim;                           // current animation
    u8 pad60[0x10];
    s16 loopAnim;                       // animation started when the current one passes its end
    s16 flags;                          // bit 0 = active
    void *anims;                        // {start, end} per animation
    u8 pad78[0x88 - 0x78];
} Anim;


static inline void addp(u32 *ot, void *p) { u32 t = getaddr24(ot); setaddr24m(ot, (u32)p << 8); setaddr24m(p, t); }

extern s16 D_80139590_state;
extern s16 D_80139A00_loading;
extern s16 D_80139A02_waitTimer;
extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;
extern Anim D_80139BD0_models[];
extern TextCursor D_80139B70_textCursor;
extern s16 D_80139894_scriptRaceWin[];
extern s16 D_8013990C_scriptRaceLose[];
extern Pad D_800E53E0_pad;

extern s32 Load_Poll_800116C0(void);
extern void Sound_StopSEResetVolume_80086248(void);
extern void Room_SetAreaBoxes_800433A0(s32);
extern RoomModel *Mem_Smalloc_8008C17C(s32);
extern void RoomModel_Bind_80015C54(RoomModel *, void *);
extern void Model_Bind_80015AE0(Anim *, void *);
extern s32 Save_LevelStatus_80096660(s32);
extern void Results_CheckAllCleared_80138AF0(void);
extern void Results_DrawSwirl_80138E74(void);
extern s16 D_80139848_scriptAllLevelsCleared[];
extern s16 D_801395EC_scriptClear[];
extern s16 D_80139678_scriptAllClear[];
extern s16 D_801397C4_scriptTimeAttack[];
extern void Results_RunScript_801374C4(void);
extern void Results_LookAt_80136000(void *, void *);
extern void RoomModels_Draw_80016F54(void);
extern void Results_UpdateModels_80137F48(Anim *);
extern void Sound_PlaySE_800878D0(s32);
extern void Results_DrawScanlines_801386B8(void);

// Per-frame step: 0 wait for the load and set up models and script, 1 open wipe, 2 run the script until a button or its end, 3 close wipe.
s32 Results_Update_801368FC(void) {
    s16 i;
    Table *base;
    RoomModel **pp;
    Rec *e;
    RoomModel *o;
    Anim *t;
    s32 *q;
    PolyFT4 *p;
    DrawBuf *buf;
    s32 k;
    s32 x;
    s32 y;
    s32 unused[2];

    switch (D_80139590_state) {
    case 0:
        if (D_80139A00_loading != 0 && Load_Poll_800116C0() < 0) {
            Sound_StopSEResetVolume_80086248();
            D_80139A00_loading = 0;
        }
        D_80139A02_waitTimer += 2;
        if (D_80139A02_waitTimer < 0x79) {
            return 0;
        }
        if (D_80139A00_loading != 0) {
            return 0;
        }
        D_80139A02_waitTimer = 0;
        Room_SetAreaBoxes_800433A0(0);
        base = (Table *)0x80154000;
        pp = &D_800B4E24_roomModels;
        D_800EC410_game.modelTable = (Table *)((u8 *)base + base->ent[10].off * 4);
        D_800EC410_game.modelPlacements = (Rec *)((u8 *)base + base->ent[11].off * 4 + 4);
        D_800EC410_game.modelCount = *(s32 *)((u8 *)base + base->ent[11].off * 4);
        *pp = Mem_Smalloc_8008C17C(D_800EC410_game.modelCount << 5);
        for (i = 0; i < D_800EC410_game.modelCount; i++) {
            D_800B4E24_roomModels[i].posX = ((Rec *)D_800EC410_game.modelPlacements)[i].x;
            D_800B4E24_roomModels[i].posZ = ((Rec *)D_800EC410_game.modelPlacements)[i].z;
            D_800B4E24_roomModels[i].posY = ((Rec *)D_800EC410_game.modelPlacements)[i].y;
            D_800B4E24_roomModels[i].areaMask = 0;
            RoomModel_Bind_80015C54(&D_800B4E24_roomModels[i], (u8 *)D_800EC410_game.modelTable + ((u16 *)D_800EC410_game.modelTable)[((Rec *)D_800EC410_game.modelPlacements)[i].model * 2 + 2] * 4);
            D_800B4E24_roomModels[i].rotOrMtx = ((Rec *)D_800EC410_game.modelPlacements)[i].rot;
            o = &D_800B4E24_roomModels[i];
            *o->model &= 0xFFFF1FFF;
            o->areaMask = 0xFFFF;
        }
        for (i = 0; i < 2; i++) {
            t = &D_80139BD0_models[i];
            Model_Bind_80015AE0(t, (u8 *)base + ((u16 *)base)[i * 2 + 2] * 4);
            q = (s32 *)(((u16 *)base)[i * 2 + 12] * 4 + (u32)base);
            t->animData = (u8 *)q + *q * 4 + 4;
            t->anims = (u8 *)base + ((u16 *)base)[i * 2 + 12] * 4 + 4;
            t->animFrame = 0;
            t->anim = 0;
            t->loopAnim = 0;
            t->flags = 0;
        }
        if (D_800EC410_game.room == 0xFF) {
            D_80139B70_textCursor.pc = (u16 *)D_80139848_scriptAllLevelsCleared;
            D_80139B70_textCursor.counterLimits = (u8 *)0x80154000 + ((Table *)0x80154000)->ent[12].off * 4;
        } else {
            switch (D_800EC410_game.gameMode) {
            case 0xC:
                if (Save_LevelStatus_80096660(D_800EC410_game.level) >= 2) {
                    D_80139B70_textCursor.pc = (u16 *)D_80139678_scriptAllClear;
                    Results_CheckAllCleared_80138AF0();
                } else {
                    D_80139B70_textCursor.pc = (u16 *)D_801395EC_scriptClear;
                    D_800EC410_game.selAdvance = 1;
                }
                break;
            case 0x14:
                D_80139B70_textCursor.pc = (u16 *)D_801397C4_scriptTimeAttack;
                break;
            case 0x19:
                if (D_800EC410_game.transitionReq.h == 8) {
                    D_80139B70_textCursor.pc = (u16 *)D_80139894_scriptRaceWin;
                } else {
                    D_80139B70_textCursor.pc = (u16 *)D_8013990C_scriptRaceLose;
                }
                break;
            }
        }
        D_80139B70_textCursor.counter = 0;
        Results_RunScript_801374C4();
        Results_LookAt_80136000(&D_80139B70_textCursor.eye, &D_80139B70_textCursor.target);
        RoomModels_Draw_80016F54();
        Results_UpdateModels_80137F48(D_80139BD0_models);
        D_80139590_state = 1;
        D_80139B70_textCursor.wipePhase = 0;
        D_80139B70_textCursor.wipeStep = 0;
        Sound_PlaySE_800878D0(0xAC);
        return 0;
    case 1:
        {
        DrawBuf *buf;
        PolyFT4 *p;
        s32 x, y;
        buf = (DrawBuf *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
        p = (PolyFT4 *)D_800EC410_game.prim;
        if (D_80139B70_textCursor.wipeStep < 6) {
            x = D_80139B70_textCursor.wipeStep * 3 * 64 / 5;
            if (x > 0xC0) {
                x = 0xC0;
            }
            y = 2;
        } else {
            y = (D_80139B70_textCursor.wipeStep - 5) * 30;
            x = 0xC0;
            if (y > 0x80) {
                y = 0x80;
            }
        }
        p->len = 9;
        p->code = 0x2D;
        p->x0 = 0xC0;
        p->y0 = 0x80 - y;
        p->x1 = x + 0xC0;
        p->y1 = 0x80 - y;
        p->x2 = 0xC0;
        p->y2 = y + 0x80;
        p->x3 = x + 0xC0;
        p->y3 = y + 0x80;
        p->tpage = D_80139B70_textCursor.wipeBuf ? 0x193 : 0x183;
        p->u0 = 0;
        p->v0 = 0;
        p->u1 = 0xC0;
        p->v1 = 0;
        p->u2 = 0;
        p->v2 = 0xFF;
        p->u3 = 0xC0;
        p->v3 = 0xFF;
        addp(&buf->ot[0xFFF], p);
        p++;
        p->len = 9;
        p->code = 0x2D;
        p->x0 = 0xC0 - x;
        p->y0 = 0x80 - y;
        p->x1 = 0xC0;
        p->y1 = 0x80 - y;
        p->x2 = 0xC0 - x;
        p->y2 = y + 0x80;
        p->x3 = 0xC0;
        p->y3 = y + 0x80;
        p->tpage = D_80139B70_textCursor.wipeBuf ? 0x190 : 0x180;
        p->u0 = 0;
        p->v0 = 0;
        p->u1 = 0xC0;
        p->v1 = 0;
        p->u2 = 0;
        p->v2 = 0xFF;
        p->u3 = 0xC0;
        p->v3 = 0xFF;
        addp(&buf->ot[0xFFF], p);
        p++;
        D_800EC410_game.prim = (u8 *)p;
        if (++D_80139B70_textCursor.wipeStep >= 0xB) {
            D_80139B70_textCursor.wipePhase = 2;
        }
        return 0;
        }
    case 2:
        Results_RunScript_801374C4();
        Results_LookAt_80136000(&D_80139B70_textCursor.eye, &D_80139B70_textCursor.target);
        RoomModels_Draw_80016F54();
        Results_UpdateModels_80137F48(D_80139BD0_models);
        if (D_800EC410_game.gameMode == 0x19) {
            Results_DrawSwirl_80138E74();
        } else {
            Results_DrawScanlines_801386B8();
        }
        if ((D_800E53E0_pad.held & D_800E53E0_pad.changed & 0x860) || (s16)*D_80139B70_textCursor.pc == 0x3FC0) {
            Sound_PlaySE_800878D0(0xAD);
            D_80139590_state = 3;
            D_80139B70_textCursor.wipePhase = 0;
            D_80139B70_textCursor.wipeStep = 10;
        }
        return 0;
    case 3:
        {
        DrawBuf *buf;
        PolyFT4 *p;
        s32 x, y;
        buf = (DrawBuf *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
        p = (PolyFT4 *)D_800EC410_game.prim;
        if (D_80139B70_textCursor.wipeStep < 6) {
            x = D_80139B70_textCursor.wipeStep * 3 * 64 / 5;
            if (x > 0xC0) {
                x = 0xC0;
            }
            y = 2;
        } else {
            x = 0xC0;
            y = (D_80139B70_textCursor.wipeStep - 5) * 30;
            if (y > 0x80) {
                y = 0x80;
            }
        }
        p->len = 9;
        p->code = 0x2D;
        p->x0 = 0xC0 - x;
        p->y0 = 0x80 - y;
        p->x1 = 0xC0;
        p->y1 = 0x80 - y;
        p->x2 = 0xC0 - x;
        p->y2 = y + 0x80;
        p->x3 = 0xC0;
        p->y3 = y + 0x80;
        p->tpage = D_80139B70_textCursor.wipeBuf ? 0x190 : 0x180;
        p->u0 = 0;
        p->v0 = 0;
        p->u1 = 0xC0;
        p->v1 = 0;
        p->u2 = 0;
        p->v2 = 0xFF;
        p->u3 = 0xC0;
        p->v3 = 0xFF;
        addp(&buf->ot[0xFFF], p);
        p++;
        p->code = 0x2D;
        p->len = 9;
        p->x0 = 0xC0;
        p->y0 = 0x80 - y;
        p->x1 = x + 0xC0;
        p->y1 = 0x80 - y;
        p->x2 = 0xC0;
        p->y2 = y + 0x80;
        p->x3 = x + 0xC0;
        p->y3 = y + 0x80;
        p->tpage = D_80139B70_textCursor.wipeBuf ? 0x193 : 0x183;
        p->u0 = 0;
        p->v0 = 0;
        p->u1 = 0xC0;
        p->v1 = 0;
        p->u2 = 0;
        p->v2 = 0xFF;
        p->u3 = 0xC0;
        p->v3 = 0xFF;
        addp(&buf->ot[0xFFF], p);
        p++;
        *(u32 *)&((Tile *)p)->r0 = 0;
        ((Tile *)p)->len = 3;
        ((Tile *)p)->code = 0x60;
        ((Tile *)p)->x = 0;
        ((Tile *)p)->y = 0;
        ((Tile *)p)->w = 0x180;
        ((Tile *)p)->h = 0x80 - y;
        addp(&buf->ot[0xFFF], p);
        p++;
        *(u32 *)&((Tile *)p)->r0 = 0;
        ((Tile *)p)->len = 3;
        ((Tile *)p)->code = 0x60;
        ((Tile *)p)->x = 0;
        ((Tile *)p)->y = y + 0x80;
        ((Tile *)p)->w = 0x180;
        ((Tile *)p)->h = 0x80 - y;
        addp(&buf->ot[0xFFF], p);
        p++;
        *(u32 *)&((Tile *)p)->r0 = 0;
        ((Tile *)p)->len = 3;
        ((Tile *)p)->code = 0x60;
        ((Tile *)p)->x = 0;
        ((Tile *)p)->y = 0;
        ((Tile *)p)->w = 0xC0 - x;
        ((Tile *)p)->h = 0x100;
        addp(&buf->ot[0xFFF], p);
        p++;
        *(u32 *)&((Tile *)p)->r0 = 0;
        ((Tile *)p)->len = 3;
        ((Tile *)p)->code = 0x60;
        ((Tile *)p)->x = x + 0xC0;
        ((Tile *)p)->y = 0;
        ((Tile *)p)->w = 0xC0 - x;
        ((Tile *)p)->h = 0x100;
        addp(&buf->ot[0xFFF], p);
        p++;
        D_800EC410_game.prim = (u8 *)p;
        if (--D_80139B70_textCursor.wipeStep < 0) {
            D_80139B70_textCursor.wipePhase = 2;
        }
        break;
        }
    }
    return 0;
}
