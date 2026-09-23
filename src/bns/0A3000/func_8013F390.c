#include "ctx.h"

typedef struct {
    u16 a, b;
} Key;

typedef struct {
    u8 pad0[0x5C];
    u16 unk5C;
    u8 pad5E[0x16];
    s16 *unk74;
    s16 *unk78;
    u8 pad7C[3];
    u8 unk7F;
    u8 pad80[8];
    Key *unk88;
} Obj;

extern u16 D_800AE9D0;
extern s32 func_80059324(SVECTOR *, Obj *, s32, s32);
void func_8013F390(Obj *obj, s32 k, s32 frame) {
    SVECTOR v;
    s16 *a;
    s16 *b;
    s32 w;
    s32 dy;
    u16 t;

    frame++;
    if (obj->unk5C == obj->unk88[obj->unk7F].a + frame) {
        a = obj->unk74;
        b = obj->unk78;
        w = -(k * 2) + 12;
        dy = (k & 1) * 14 + 10;
        v.vx = (a[0] * w + b[0] * (16 - w)) / 16;
        v.vy = a[1] + dy;
        v.vz = (a[2] * w + b[2] * (16 - w)) / 16;
        t = D_800AE9D0 * 5 + 1;
        D_800AE9D0 = t;
        func_80059324(&v, obj, 6, (u16)((t >> 8) % 5));
    }
}
