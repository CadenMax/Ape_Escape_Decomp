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
    u8 unk0;
    u8 unk1;
    u8 unk2[2];
    u16 unk4;
    u16 unk6;
    u16 unk8;
    u16 unkA;
    u8 unkC;
    u8 unkD;
    u8 unkE;
    u8 unkF;
} Entry;

typedef struct {
    s32 count;
    Entry *ptr;
} List;

extern Game D_800EC410_game;
extern List D_800B99B0_vramMoveList;
extern void func_8002B3A0(void *, Rect *, s32, s32);

// Walks the texture-animation list D_800B99B0_vramMoveList and adds VRAM-copy (MoveImage) packets, e.g. type 2 scrolls a rect by frame * speed. Called by Game_InGame and bns/007000.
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
    for (; e->unk0 != 0; e++) {
        switch (e->unk0) {
        case 2:
            off = ((frame * e->unkF) / 4) % e->unkD;
            if (e->unkE == 0) {
                off = e->unkD - off;
            }
            r.x = e->unk8;
            r.y = e->unkA + off;
            r.w = e->unkC;
            r.h = e->unkD - off;
            func_8002B3A0(prim, &r, e->unk4, e->unk6);
            ((Tag *)prim)->addr = ot->addr;
            ot->addr = (u32)prim;
            prim += 24;
            if (off != 0) {
                r.y = e->unkA;
                r.h = off;
                func_8002B3A0(prim, &r, e->unk4, e->unk6 + e->unkD - off);
                ((Tag *)prim)->addr = ot->addr;
                ot->addr = (u32)prim;
                prim += 24;
            }
            break;
        case 1:
            if (e->unk1 != 0) break;
            if ((frame + e->unkE) % e->unkF != 0) break;
            r.x = e->unk4;
            r.y = e->unk6;
            r.w = e->unkC;
            r.h = e->unkD;
            func_8002B3A0(prim, &r, e->unk8, e->unkA);
            ((Tag *)prim)->addr = ot->addr;
            ot->addr = (u32)prim;
            prim += 24;
            break;
        case 3:
            off = (D_800EC410_game.bufIdx != 0) << 8;
            r.x = e->unk4;
            r.y = e->unk6 + off;
            r.w = e->unkC;
            r.h = e->unkD;
            func_8002B3A0(prim, &r, e->unk8, e->unkA);
            ((Tag *)prim)->addr = ot->addr;
            ot->addr = (u32)prim;
            prim += 24;
            break;
        }
    }
    D_800EC410_game.prim = prim;
}
