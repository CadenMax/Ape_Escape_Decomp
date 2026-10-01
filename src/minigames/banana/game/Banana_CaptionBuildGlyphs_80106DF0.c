#include "ctx.h"

typedef struct {
    s16 x, y, w, h;
} Rect;

typedef struct {
    u8 data[0x200];
} Blk;

typedef struct {
    u8 pad0[0x624];
    u16 unk624;
    u16 unk626;
    u8 pad628[4];
    Blk unk62C[19];
    u16 unk2C2C[24];
    u8 pad2C5C[3];
    u8 unk2C5F;
} Obj;

extern void func_80107810(void *, s32, s32);
extern void Banana_GlyphFromKrom_80106FA4(Obj *, u16 *, Blk *);
extern void LoadImage_80108B18(Rect *, void *);
extern void DrawSync_8010886C(s32);

void Banana_CaptionBuildGlyphs_80106DF0(Obj *o) {
    Blk buf;
    Rect r;
    Rect r0;
    s32 i;

    func_80107810(&r0, 0, 8);
    r0.x = o->unk624;
    r0.y = o->unk626;
    r0.w = 16;
    r0.h = 16;
    r = r0;
    for (i = 0; i < o->unk2C5F; i++) {
        r.x = o->unk624 + (i % 4) * 16;
        r.y = o->unk626 + (i / 4) * 16;
        Banana_GlyphFromKrom_80106FA4(o, &o->unk2C2C[i], &buf);
        LoadImage_80108B18(&r, &buf);
        o->unk62C[i] = buf;
        DrawSync_8010886C(0);
    }
}
