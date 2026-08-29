#include "ctx.h"

typedef struct Unk60 {
    u8 unk0[6];
    s16 unk6;
} Unk60;

typedef struct Unk8013F2EC {
    u8 unk00[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 unk30[0x2C];
    s16 unk5C;
    s16 unk5E;
    Unk60 unk60;
} Unk8013F2EC;

extern void func_80052058(Unk8013F2EC *, void *);
extern void func_800520C8(Unk8013F2EC *, void *);

void func_8013F2EC(Unk8013F2EC *src, Unk8013F2EC *dst, void *arg2) {
    func_80052058(dst, arg2);
    func_800520C8(dst, arg2);
    dst->unk5C = 0;
    dst->unk60.unk6 = 3;
    dst->unk60 = src->unk60;
    dst->unk24 = src->unk24;
    dst->unk28 = src->unk28;
    dst->unk2C = src->unk2C;
}
