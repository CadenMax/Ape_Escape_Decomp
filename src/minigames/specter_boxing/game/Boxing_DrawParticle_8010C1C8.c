// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES_SetDrawMode
#define DECLARES_D_80135D28_primCursor
#include "ctx.h"
#include "libgpu.h"
#include "gte_extra.h"
#include "boxing.h"

// Declared as taking p as void * and tw as s32 (Sony's declaration in libgpu.h: void SetDrawMode(DR_MODE *p, int dfe,
// int dtd, int tpage, RECT *tw)): the shipped code in this file needs it.
extern void SetDrawMode(void *, s32, s32, s32, s32);

typedef struct FT4 {
    u8 tag0;
    u8 tag1;
    u8 tag2;
    u8 len;
    u32 rgbc;
    s32 xy0;
    u16 uv0;
    u16 clut;
    s32 xy1;
    u16 uv1;
    u16 tpage;
    s32 xy2;
    u16 uv2;
    u16 pad0;
    s32 xy3;
    u16 uv3;
    u16 pad1;
} FT4;

// Declared as `FT4 *D_80135D28_primCursor` (mini2_sprt.h declares `SPRT *D_80135D28_primCursor`): the shipped code in
// this file needs it.
extern FT4 *D_80135D28_primCursor;

void Boxing_DrawParticle_8010C1C8(BoxingParticle *o, u32 *ot, s16 flag) {
    u8 *dm;
    s16 c;
    s32 t;
    s32 h;
    s32 z;
    s32 sxy;
    s16 size;
    s32 w;
    u32 *e;
    // never used: reserves its bytes of the frame, which the other locals' stack offsets need; needed for the byte match
    u8 unused[8];

    gte_ldv0(&o->pos);
    dm = (u8 *)D_80135D28_primCursor;
    D_80135D28_primCursor = (FT4 *)(dm + sizeof(DR_MODE));
    gte_rtps_b();
    D_80135D28_primCursor->len = 9;
    t = o->life * 16 + 0x20;
    if (t > 0x80) {
        c = 0x80;
    } else {
        c = t;
    }

    D_80135D28_primCursor->rgbc = c | (c << 8) | (c << 16) | 0x2F000000;
    gte_ReadSZ3SXY2(z, sxy);
    z = (u32)z >> 2;
    if (z > 0) {
        size = ((o->scale * o->size) >> 4 << 11) / z;
        if (size > 0x60) {
            size = 0x60;
        }

        if (flag != 0 && size > 0x10) {
            size = (size + 0x10) >> 1;
        }

        z -= 0x204;
        if ((u16)z < 0x3FF) {
            w = size;
            SetDrawMode(dm, 0, 1, o->tex->tpage & 0xFF9F, 0);
            e = ot - z;
            AddPrim(e, dm);
            h = w << 16;
            D_80135D28_primCursor->xy0 = sxy - w - h;
            D_80135D28_primCursor->xy1 = sxy + w - h;
            D_80135D28_primCursor->xy2 = sxy - w + h;
            D_80135D28_primCursor->xy3 = sxy + w + h;
            D_80135D28_primCursor->uv0 = o->tex->uv0;
            D_80135D28_primCursor->uv1 = o->tex->uv1;
            D_80135D28_primCursor->uv2 = o->tex->uv2;
            D_80135D28_primCursor->uv3 = o->tex->uv3;
            D_80135D28_primCursor->tpage = o->tex->tpage;
            D_80135D28_primCursor->clut = o->tex->clut;
            AddPrim(e, D_80135D28_primCursor);
            D_80135D28_primCursor++;
        }
    }
}
