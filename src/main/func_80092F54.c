#include "ctx.h"

typedef struct Slot80092F54 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
} Slot80092F54;

typedef struct Arg80092F54 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
} Arg80092F54;

typedef struct Unk800EC410 {
    u8 unk0[0x8228];
    Slot80092F54 *unk8228;
} Unk800EC410;

typedef struct Item80092F54 {
    u8 unk0[0x20];
} Item80092F54;

extern Unk800EC410 D_800EC410;
extern Item80092F54 *D_800B4E24;
extern void func_80015CE8(void *arg0, s32 arg1);

s32 func_80092F54(Arg80092F54 *arg0) {
    s16 idx;
    s32 count;
    s32 i;
    Slot80092F54 *p;

    idx = arg0->unkA;
    if ((idx >= 0) && (arg0->unkC >= 0) && (arg0->unkE >= 0)) {
        p = &D_800EC410.unk8228[idx];
        count = p->unk16;
        for (i = 0; i < arg0->unk8; i++) {
            if (i < count) {
                func_80015CE8(&D_800B4E24[arg0->unkC + i], arg0->unkE);
            }
        }
    }
    return 0;
}
