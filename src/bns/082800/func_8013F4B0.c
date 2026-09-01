#include "ctx.h"

typedef struct UnkBytes8 {
    u8 b[8];
} UnkBytes8;

typedef struct Unk8013FD8C {
    u8 unk00[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 unk30[0x30];
    UnkBytes8 unk60;
    u8 unk68[0x28];
} Unk8013FD8C;

typedef struct UnkD80144690 {
    u8 unk00[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 unk30[0x2C];
    s16 unk5C;
    u8 unk5E[2];
    UnkBytes8 unk60;
    s16 unk68;
    u8 unk6A[6];
} UnkD80144690;

extern void func_80052058(UnkD80144690 *, s32);
extern void func_800520C8(UnkD80144690 *, s32);

void func_8013F4B0(Unk8013FD8C *arg0, UnkD80144690 *arg1, s32 arg2) {
    func_80052058(arg1, arg2);
    func_800520C8(arg1, arg2);
    arg1->unk5C = 0;
    *(s16 *)&arg1->unk60.b[6] = 3;
    arg1->unk60 = arg0->unk60;
    arg1->unk24 = arg0->unk24;
    arg1->unk28 = arg0->unk28;
    arg1->unk2C = arg0->unk2C;
}
