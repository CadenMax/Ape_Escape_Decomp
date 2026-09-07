#include "ctx.h"

typedef struct Unk8013DD64_Elem {
    char pad0[0x16];
    s16 unk16;
} Unk8013DD64_Elem;

typedef struct Unk8013DD64_Big {
    u8 pad0[0x8228];
    Unk8013DD64_Elem *unk8228;
} Unk8013DD64_Big;

typedef struct Unk8013DD64_Obj {
    char pad0[8];
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
} Unk8013DD64_Obj;

extern Unk8013DD64_Big D_800EC410;
extern u8 *D_800B4E24;
extern void func_80015CE8(void *, s16);

s32 func_8013DD64(Unk8013DD64_Obj *obj) {
    s16 idx;
    s32 lim;
    s32 i;
    Unk8013DD64_Elem *p;

    idx = obj->unkA;
    if ((idx >= 0) && (obj->unkC >= 0) && (obj->unkE >= 0)) {
        p = &D_800EC410.unk8228[idx];
        lim = p->unk16;
        for (i = 0; i < obj->unk8; i++) {
            if (i < lim - obj->unk10) {
                func_80015CE8(D_800B4E24 + ((obj->unkC + i) << 5), obj->unkE);
            }
        }
    }
    return 0;
}
