#include "ctx.h"

typedef struct {
    u8 pad0[0x24];
    s32 x;
    u8 pad28[0x50 - 0x28];
    s32 unk50;
    u8 pad54[0x74 - 0x54];
} Item;

typedef struct {
    u32 frame;
    void *prim;
    u32 *ot;
} GfxState;

extern Item D_8013FEA0[5];
extern GfxState D_800EC410;
extern MATRIX D_800E7DC0;
extern u8 D_8013EF64[];
extern u8 D_8013EF74[];
extern u8 D_8013EF84[];
extern u8 D_8013EF94[];
extern u8 D_8013EFA4[];

extern void func_8013BC68(Item *);
extern void func_8013BE9C(Item *);
extern void func_8013C124(Item *);
extern void func_8013C3A8(Item *);
extern void func_8013C630(Item *);
extern void func_80138390(s32);
extern void func_801383A8(s32, s32, u8 *, s32);
extern void Model_Draw_80017CF4(u32 *, MATRIX *, Item *);
extern void func_80017F1C(u32 *, MATRIX *, Item *, s32);

void func_8013D948(void) {
    s32 i;
    Item *it;

    for (i = 0; i < 5; i++) {
        s32 x, v;
        it = &D_8013FEA0[i];
        it->x -= 0x20;
        x = it->x;
        if (D_800EC410.frame < 0x980) {
            v = x < -0x300 ? -0x300 : (x > 0x1000 ? 0x1000 : x);
        } else {
            v = x < -0x1000 ? -0x1000 : (x > 0x1000 ? 0x1000 : x);
        }
        it->x = v;
        switch (i) {
        case 0:
            func_8013BC68(it);
            func_80138390(0);
            func_801383A8((it->x >> 3) + 0xF0, 0x34, D_8013EF64, 0x808080);
            break;
        case 1:
            func_8013BE9C(it);
            func_80138390(1);
            func_801383A8((it->x >> 3) + 0xF0, 0x56, D_8013EF74, 0x808080);
            break;
        case 2:
            func_8013C124(it);
            func_80138390(0);
            func_801383A8((it->x >> 3) + 0xF0, 0x78, D_8013EF84, 0x808080);
            break;
        case 3:
            func_8013C3A8(it);
            func_80138390(1);
            func_801383A8((it->x >> 3) + 0xF0, 0x9A, D_8013EF94, 0x808080);
            break;
        case 4:
            func_8013C630(it);
            func_80138390(0);
            func_801383A8((it->x >> 3) + 0xF0, 0xBC, D_8013EFA4, 0x808080);
            break;
        }
        switch (it->unk50) {
        case 0:
            Model_Draw_80017CF4(D_800EC410.ot, &D_800E7DC0, it);
            break;
        case 1:
            func_80017F1C(D_800EC410.ot, &D_800E7DC0, it, 6);
            break;
        }
    }
}
