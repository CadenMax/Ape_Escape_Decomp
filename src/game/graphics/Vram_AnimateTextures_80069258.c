#include "ctx.h"
#include "game.h"

typedef struct {
    s16 x, y, w, h;
} Rect;

typedef struct {
    u32 addr:24, len:8;
} Tag;

typedef struct {
    Tag ot[4096];
    u8 pad[0x78];
} DrawBuf;

typedef struct {
    u8 type;                            // entry type (1, 2, 3; 0 ends the list)
    u8 unk1;                            // type 1 is copied by Vram_MoveList only when 1, and per frame by Vram_AnimateTextures only when 0
    u8 unk2[2];
    u16 x;                              // VRAM x: copy source (Vram_MoveList types 1/2, Vram_AnimateTextures types 1/3); copy destination of Vram_AnimateTextures type 2
    u16 y;                              // VRAM y: copy source (Vram_MoveList types 1/2, Vram_AnimateTextures types 1/3); copy destination of Vram_AnimateTextures type 2
    u16 x2;                             // second VRAM x: copy destination (Vram_MoveList types 1/2, Vram_AnimateTextures types 1/3); scroll source of Vram_AnimateTextures type 2
    u16 y2;                             // second VRAM y: copy destination (Vram_MoveList types 1/2, Vram_AnimateTextures types 1/3); scroll source of Vram_AnimateTextures type 2
    u8 w;                               // rect width
    u8 h;                               // rect height (also the type-2 scroll period)
    u8 unkE;                            // per type: type 2 scroll direction (0 = reversed), type 1 frame phase
    u8 unkF;                            // per type: type 2 scroll speed (frame * unkF / 4), type 1 period in frames
} Entry;

typedef struct {
    s32 count;
    Entry *ptr;
} List;

extern Game D_800EC410_game;
extern List D_800B99B0_vramMoveList;
extern void SetDrawMove(void *, Rect *, s32, s32);

// Walks the texture-animation list D_800B99B0_vramMoveList and links DrawMove (SetDrawMove) packets at ot[4095]: type 2
// scrolls a rect by frame * speed / 4, type 1 copies every unkF frames, type 3 copies from the current draw buffer's
// half (y + 0x100 for bufIdx 1). Callers: Game_InGame, the level select module (bns 027800) and Cutscene_PlayInGame (bns 000000).
void Vram_AnimateTextures_80069258(void) {
    Rect r;
    Entry *e;
    u8 *prim;
    Tag *ot;
    s32 frame;
    s32 off;
    DrawBuf *buf;

    if (D_800B99B0_vramMoveList.count == 0) {
        return;
    }

    e = D_800B99B0_vramMoveList.ptr;
    buf = (DrawBuf *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
    ot = &buf->ot[4095];
    prim = D_800EC410_game.prim;
    frame = D_800EC410_game.frame;

    for (; e->type != 0; e++) {
        switch (e->type) {
        case 2:
            off = ((frame * e->unkF) / 4) % e->h;

            if (e->unkE == 0) {
                off = e->h - off;
            }

            r.x = e->x2;
            r.y = e->y2 + off;
            r.w = e->w;
            r.h = e->h - off;
            SetDrawMove(prim, &r, e->x, e->y);
            ((Tag *)prim)->addr = ot->addr;
            ot->addr = (u32)prim;
            prim += 24;

            if (off != 0) {
                r.y = e->y2;
                r.h = off;
                SetDrawMove(prim, &r, e->x, e->y + e->h - off);
                ((Tag *)prim)->addr = ot->addr;
                ot->addr = (u32)prim;
                prim += 24;
            }
            break;
        case 1:
            if (e->unk1 != 0) break;

            if ((frame + e->unkE) % e->unkF != 0) break;
            r.x = e->x;
            r.y = e->y;
            r.w = e->w;
            r.h = e->h;
            SetDrawMove(prim, &r, e->x2, e->y2);
            ((Tag *)prim)->addr = ot->addr;
            ot->addr = (u32)prim;
            prim += 24;
            break;
        case 3:
            off = (D_800EC410_game.bufIdx != 0) << 8;
            r.x = e->x;
            r.y = e->y + off;
            r.w = e->w;
            r.h = e->h;
            SetDrawMove(prim, &r, e->x2, e->y2);
            ((Tag *)prim)->addr = ot->addr;
            ot->addr = (u32)prim;
            prim += 24;
            break;
        }
    }

    D_800EC410_game.prim = prim;
}
