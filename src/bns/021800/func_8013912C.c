#include "ctx.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
} TriEntry;

typedef struct {
    s16 x;
    s16 y;
} Pos2D;

extern Pos2D D_8013B9D8;
extern u8 D_8013B4CC[];

extern void *func_801361D8(void *, s16);
extern void func_80139660(void *);

void func_8013912C(TriEntry *arg0, s32 arg1) {
    if ((arg1 > 0) && (arg0[0].unk0 >= 0)) {
        D_8013B9D8.x = arg0[0].unk2;
        D_8013B9D8.y = arg0[0].unk4;
        func_80139660(func_801361D8(&D_8013B4CC, arg0[0].unk0));
        if ((arg1 >= 2) && (arg0[1].unk0 >= 0)) {
            D_8013B9D8.x = arg0[1].unk2;
            D_8013B9D8.y = arg0[1].unk4;
            func_80139660(func_801361D8(&D_8013B4CC, arg0[1].unk0));
            if ((arg1 >= 3) && (arg0[2].unk0 >= 0)) {
                D_8013B9D8.x = arg0[2].unk2;
                D_8013B9D8.y = arg0[2].unk4;
                func_80139660(func_801361D8(&D_8013B4CC, arg0[2].unk0));
            }
        }
    }
}
