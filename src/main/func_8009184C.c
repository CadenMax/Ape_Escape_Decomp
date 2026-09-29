#include "ctx.h"

typedef struct {
    u16 x, y, z;
} Vec16_3;

typedef struct {
    char unk0[0x18];
    u16 unk18;
    char unk1A[0x18];
    s16 unk32;
    char unk34[0x4];
} Item;

typedef struct {
    char pad0[0x812C];
    u16 unk812C;
    u16 unk812E;
    char pad1[0x8214 - 0x8130];
    Item *unk8214;
} Struct800EC410;

typedef struct {
    char unk0[0x2];
    s16 unk2;
    s16 unk4;
    char unk6[0x6];
    s16 unkC;
} Arg8009184C;

extern Struct800EC410 D_800EC410;
extern void Sound_PlaySEAt_80087AF8(s32, Vec16_3 *);

s32 func_8009184C(Arg8009184C *arg0) {
    Item *item;
    s16 state;

    item = &D_800EC410.unk8214[arg0->unk4];
    state = arg0->unk2;
    if (state == 1) {
        if (item->unk32 == state) {
            if ((D_800EC410.unk812C != 6) && (D_800EC410.unk812E != 0x65)) {
                Sound_PlaySEAt_80087AF8(0x9B, (Vec16_3 *) item);
            }
        }
        if (item->unk32 >= arg0->unkC) {
            item->unk18 = (item->unk18 & 0xFFF0) | 1;
            arg0->unk2 = 2;
            if ((D_800EC410.unk812C != 6) && (D_800EC410.unk812E != 0x65)) {
                Sound_PlaySEAt_80087AF8(0x9B, (Vec16_3 *) item);
            }
        }
    }
    return 0;
}
