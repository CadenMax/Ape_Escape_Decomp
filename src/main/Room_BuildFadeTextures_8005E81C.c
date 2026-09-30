#include "ctx.h"

typedef struct {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} Rect8;

typedef struct {
    u8 r;
    u8 g;
    u8 b;
    u8 pad;
} Color4;

extern Rect8 D_800A5AE0_fadeTexDstRect;
extern Rect8 D_800B9990_fadeTexRects[];

extern u16 *Mem_Smalloc_8008C17C(s32 size);
extern void Mem_Sfree_8008C144(u16 *ptr);
extern void func_800289F8(Rect8 *rect, u16 *buf);
extern void func_80028998(Rect8 *rect, u16 *buf);
extern void func_800286EC(s32 arg0);

// // Room_Enter (levelHeader unk2A set): StoreImages the rect and LoadImages 7 copies faded toward the header's colour (bytes 0x24-0x27) in 1/8 steps at x 0x240+, keeping the rect in D_800B9990_fadeTexRects[idx]; Room_DrawFadeTextures draws them.
void Room_BuildFadeTextures_8005E81C(Rect8 *rect, s32 idx, Color4 col) {
    Rect8 dstRect;
    u16 *src;
    u16 *dst;
    s32 i;
    s32 j;
    u16 c;
    s32 r;
    s32 g;
    s32 b;
    s32 a;
    s32 nr;
    s32 ng;
    s32 nb;
    s32 cr;
    s32 cg;
    s32 cb;

    dstRect = D_800A5AE0_fadeTexDstRect;
    src = Mem_Smalloc_8008C17C(0x1000);
    dst = Mem_Smalloc_8008C17C(0x1000);
    func_800289F8(rect, src);
    cr = col.r;
    cg = col.g;
    cb = col.b;
    D_800B9990_fadeTexRects[idx] = *rect;
    func_800286EC(0);
    func_80028998(&dstRect, src);

    for (i = 1; i < 8; i++) {
        for (j = 0; j < rect->w * rect->h; j++) {
            c = src[j];
            a = c >> 15;
            r = (c & 0x1F) << 3;
            g = (c >> 2) & 0xF8;
            b = (c >> 7) & 0xF8;
            if (c != 0) {
                nr = r + (cr - r) * i / 8;
                ng = g + (cg - g) * i / 8;
                nb = b + (cb - b) * i / 8;
                nr = (nr < 0) ? 0 : ((nr > 255) ? 255 : nr);
                ng = (ng < 0) ? 0 : ((ng > 255) ? 255 : ng);
                nb = (nb < 0) ? 0 : ((nb > 255) ? 255 : nb);
            } else {
                nr = r;
                ng = g;
                nb = b;
            }
            dst[j] = (a << 15) | ((nb & 0xF8) << 7) | ((ng & 0xF8) << 2) | (((u32) nr & 0xF8) >> 3);
        }
        dstRect.x = (i % 4) * 16 + 0x240;
        dstRect.y = (i / 4) * 128 + 0x100;
        func_80028998(&dstRect, dst);
        func_800286EC(0);
    }
    Mem_Sfree_8008C144(src);
    Mem_Sfree_8008C144(dst);
}
