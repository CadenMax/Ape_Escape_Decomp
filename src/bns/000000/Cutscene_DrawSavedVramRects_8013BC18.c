#include "ctx.h"
#include "tag24.h"
#include "game.h"

typedef struct {
    s16 x, y, w, h;
} Rect;

extern Game D_800EC410_game;
extern Rect D_8013C810_vramStripRect;
extern Rect D_8013C820_savedVramRects[];
extern s32 D_8013C850_savedVramRectCount;
extern void func_8002B3A0(u8 *, Rect *, s32, s32);
extern void func_8002B400(u8 *, s32);

static inline void addp(void *ot, void *p) { u32 t = getaddr24(ot); setaddr24(ot, (u32)p << 8); setaddr24m(p, t); }

// No caller: SetDrawMove of the six 64-wide rects D_8013C820_savedVramRects into draw-area columns i * 64 (y = draw offset), then SetDrawStp(1).
void Cutscene_DrawSavedVramRects_8013BC18(void) {
    u8 *prim;
    Rect r;
    s32 i;

    prim = D_800EC410_game.prim;
    r = D_8013C810_vramStripRect;
    r.y = D_800EC410_game.db[D_800EC410_game.bufIdx].draw.ofs[1];
    for (i = 0; i < D_8013C850_savedVramRectCount; i++) {
        r.x = i << 6;
        func_8002B3A0(prim, &r, D_8013C820_savedVramRects[i].x, D_8013C820_savedVramRects[i].y);
        addp(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, prim);
        prim += 0x18;
    }
    func_8002B400(prim, 1);
    addp(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, prim);
    D_800EC410_game.prim = prim + 0xC;
}
