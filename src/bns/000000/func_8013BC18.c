#include "ctx.h"
#include "tag24.h"
#include "game.h"

typedef struct {
    s16 x, y, w, h;
} Rect;

typedef struct {
    Rect clip;
    s16 ofs[2];
    u8 pad[0x5C - 0xC];
} DrawEnv;

// The draw buffers seen from the start of D_800EC410, down to the DRAWENV.
typedef struct {
    u8 pad[0x10];
    DrawEnv draw;
    u8 pad6C[0x400C];
} DrawView;

extern Game D_800EC410;
extern Rect D_8013C810;
extern Rect D_8013C820[];
extern s32 D_8013C850;
extern void func_8002B3A0(u8 *, Rect *, s32, s32);
extern void func_8002B400(u8 *, s32);

static inline void addp(void *ot, void *p) { u32 t = getaddr24(ot); setaddr24(ot, (u32)p << 8); setaddr24m(p, t); }

void func_8013BC18(void) {
    u8 *prim;
    Rect r;
    s32 i;

    prim = D_800EC410.prim;
    r = D_8013C810;
    r.y = ((DrawView *)&D_800EC410)[D_800EC410.bufIdx].draw.ofs[1];
    for (i = 0; i < D_8013C850; i++) {
        r.x = i << 6;
        func_8002B3A0(prim, &r, D_8013C820[i].x, D_8013C820[i].y);
        addp(D_800EC410.db[D_800EC410.bufIdx].ot, prim);
        prim += 0x18;
    }
    func_8002B400(prim, 1);
    addp(D_800EC410.db[D_800EC410.bufIdx].ot, prim);
    D_800EC410.prim = prim + 0xC;
}
