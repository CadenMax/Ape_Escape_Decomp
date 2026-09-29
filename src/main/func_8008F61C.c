#include "ctx.h"

typedef struct {
    u16 x, y, z;
} Vec16_3_8F61C;

typedef struct {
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
    u16 unk16;
    char pad18[0xC];
    Vec16_3_8F61C unk24;
    char pad2A[0xE];
} Entity8F61C;

typedef struct {
    char pad0[0x16];
    s16 unk16;
} Item8F61C;

typedef struct {
    char pad0[0x12];
    s16 unk12;
    s16 unk14;
    u16 unk16;
    char pad18[0x8];
} Tbl8F61C;

typedef struct {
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
} Arg8F61C;

typedef struct {
    char pad0[0x8214];
    Entity8F61C *unk8214;
    char pad8218[0x10];
    Item8F61C *unk8228;
} Struct800EC410;

extern Struct800EC410 D_800EC410;
extern Tbl8F61C *D_800B4E24;

extern void Sound_PlaySEAt_80087AF8(s32, Entity8F61C *);
extern s32 func_8005BBB8(s32);
extern s32 func_800879B8(s16, s16);
extern void Sound_StopSE_80088144(s32, s16);
extern void func_80087C0C(s32, s16, s32, Vec16_3_8F61C *);

s32 func_8008F61C(Arg8F61C *arg0) {
    Entity8F61C *ent;
    Item8F61C *item;
    s32 idx0;
    s32 idx1;
    s32 idx2;
    s32 idx3;
    s32 idx4;
    s32 sum;
    s32 res;

    sum = 0;
    ent = &D_800EC410.unk8214[arg0->unk4];
    idx0 = arg0->unkE;
    if (idx0 >= 0) {
        item = &D_800EC410.unk8228[idx0];
        sum = item->unk16;
    }
    idx1 = arg0->unk10;
    if (idx1 >= 0) {
        item = &D_800EC410.unk8228[idx1];
        sum += item->unk16;
    }

    if (ent->unk8 < sum) {
        idx2 = ent->unkE;
        if (idx2 >= 0) {
            D_800B4E24[idx2].unk16 = 0;
        }
        arg0->unk2 = 0;
    } else if (sum <= 0) {
        if (arg0->unk2 == 5) {
            res = func_8005BBB8(ent->unk16);
            if (res >= 0) {
                Sound_PlaySEAt_80087AF8(res, ent);
            }
        }
        arg0->unk2 = 3;
    } else {
        idx3 = ent->unkE;
        if (idx3 >= 0) {
            D_800B4E24[idx3].unk16 = 0xFFFF;
        }
        arg0->unk2 = 5;
    }

    if (sum > 0) {
        if (arg0->unk12 < 0) {
            arg0->unk12 = func_800879B8(1, 0x7F);
        } else {
            func_80087C0C(0x7F, arg0->unk12, 0x1800, &ent->unk24);
        }
    } else {
        if (arg0->unk12 >= 0) {
            Sound_StopSE_80088144(0x7F, arg0->unk12);
            arg0->unk12 = -1;
        }
    }

    idx4 = ent->unkE;
    ent->unk2 = ent->unk24.y - sum;
    if (idx4 >= 0) {
        D_800B4E24[idx4].unk12 = ent->unk24.y - sum;
    }
    return 0;
}
