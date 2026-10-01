#include "ctx.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 unk4;
    u8 unk5;
    s16 ang0;
    s16 ang;
    s16 step;
    s8 count;
    u8 padD;
} Swing;

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 unk4;
    u8 unk5;
    u8 unk6[5];
} Blink;

typedef struct {
    u32 tag;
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
} Ft4;

typedef struct {
    s16 x;
    s16 y;
} Pos;

typedef struct {
    Ft4 a[6];
    Ft4 b[6];
    u8 pad1E0[0x1F8 - 0x1E0];
    Pos pos[6];
    Swing swing[2];
    Blink blink[2];
} Obj;

extern void Banana_DancerArmMove_80104F30(Obj *, s32);
extern void Banana_DancerArmRotate_80104DD4(Obj *, s32);
extern s32 func_80107840(void);

void Banana_DancerArmUpdate_801046C4(Obj *o, s32 i) {
    s32 tbl[2] = {4, 5};
    s32 st;

    st = o->swing[i].unk0;
    if (st == 1) {
        Banana_DancerArmMove_80104F30(o, i);
    } else if (st >= 2) {
        if (st < 4) {
            Banana_DancerArmRotate_80104DD4(o, i);
        }
    }
    if (o->blink[i].unk1 == 1) {
        if ((s8)o->blink[i].unk4 < 0) {
            o->blink[i].unk1 = 0;
            o->blink[i].unk6[0] = 0;
            o->blink[i].unk6[1] = 0;
            (o->a + *(tbl + i))->u0 = 0;
            (o->a + *(tbl + i))->v0 = 100;
            (o->a + *(tbl + i))->u1 = 30;
            (o->a + *(tbl + i))->v1 = 100;
            (o->a + *(tbl + i))->u2 = 0;
            (o->a + *(tbl + i))->v2 = 130;
            (o->a + *(tbl + i))->u3 = 30;
            (o->a + *(tbl + i))->v3 = 130;
            (o->b + *(tbl + i))->u0 = 0;
            (o->b + *(tbl + i))->v0 = 100;
            (o->b + *(tbl + i))->u1 = 30;
            (o->b + *(tbl + i))->v1 = 100;
            (o->b + *(tbl + i))->u2 = 0;
            (o->b + *(tbl + i))->v2 = 130;
            (o->b + *(tbl + i))->u3 = 30;
            (o->b + *(tbl + i))->v3 = 130;
        } else if ((s8)--o->blink[i].unk5 < 0) {
            o->blink[i].unk5 = 4;
            o->blink[i].unk4--;
            o->blink[i].unk6[0] = (func_80107840() - 0x3FFF) % 2;
            o->blink[i].unk6[1] = (func_80107840() - 0x3FFF) % 2;
            if (o->blink[i].unk4 & 1) {
                (o->a + *(tbl + i))->u0 = 0;
                (o->a + *(tbl + i))->v0 = 100;
                (o->a + *(tbl + i))->u1 = 30;
                (o->a + *(tbl + i))->v1 = 100;
                (o->a + *(tbl + i))->u2 = 0;
                (o->a + *(tbl + i))->v2 = 130;
                (o->a + *(tbl + i))->u3 = 30;
                (o->a + *(tbl + i))->v3 = 130;
                (o->b + *(tbl + i))->u0 = 0;
                (o->b + *(tbl + i))->v0 = 100;
                (o->b + *(tbl + i))->u1 = 30;
                (o->b + *(tbl + i))->v1 = 100;
                (o->b + *(tbl + i))->u2 = 0;
                (o->b + *(tbl + i))->v2 = 130;
                (o->b + *(tbl + i))->u3 = 30;
                (o->b + *(tbl + i))->v3 = 130;
            } else {
                (o->a + *(tbl + i))->u0 = 30;
                (o->a + *(tbl + i))->v0 = 100;
                (o->a + *(tbl + i))->u1 = 0;
                (o->a + *(tbl + i))->v1 = 100;
                (o->a + *(tbl + i))->u2 = 30;
                (o->a + *(tbl + i))->v2 = 130;
                (o->a + *(tbl + i))->u3 = 0;
                (o->a + *(tbl + i))->v3 = 130;
                (o->b + *(tbl + i))->u0 = 30;
                (o->b + *(tbl + i))->v0 = 100;
                (o->b + *(tbl + i))->u1 = 0;
                (o->b + *(tbl + i))->v1 = 100;
                (o->b + *(tbl + i))->u2 = 30;
                (o->b + *(tbl + i))->v2 = 130;
                (o->b + *(tbl + i))->u3 = 0;
                (o->b + *(tbl + i))->v3 = 130;
            }
        }
    }
    o->pos[*(tbl + i)].x = (s8)o->swing[i].unk3 / 4 + (s8)o->blink[i].unk6[0];
    o->pos[*(tbl + i)].y = (s8)o->swing[i].unk4 / 4 + (s8)o->blink[i].unk6[1];
}
