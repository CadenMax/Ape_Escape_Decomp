#include "ctx.h"

typedef struct Unk8013E034 {
    u8 unk00[0x24];
    s16 unk24;
    s16 unk26;
    s32 unk28;
    s16 unk2C;
    u8 unk2E[0x80 - 0x2E];
    u8 unk80;
    u8 unk81[0x96 - 0x81];
    s16 unk96;
    u8 unk98[0xC8 - 0x98];
    u8 unkC8;
    u8 unkC9[0xD4 - 0xC9];
    s16 unkD4;
    u8 unkD6[0xE0 - 0xD6];
    u32 unkE0;
} Unk8013E034;

extern void func_8013DC70(s16, s16, s16);
extern void Obj_PlaySE_80055424(Unk8013E034 *, s32);
extern s32 Obj_Countdown_800558AC(Unk8013E034 *, s32);
extern void func_80052058(Unk8013E034 *, s32);
extern void func_80052154(Unk8013E034 *, s32);

void func_8013DF60(Unk8013E034 *arg0) {
    func_8013DC70(arg0->unk24, arg0->unk28, arg0->unk2C);
    Obj_PlaySE_80055424(arg0, 0xB1);
    arg0->unk80 = 0xB;
    Obj_Countdown_800558AC(arg0, 0x3C);
    func_80052058(arg0, 0x6E);
    func_80052154(arg0, 0x6E);
    arg0->unkD4 = 0xC00;
    arg0->unkC8 = 0;
    arg0->unk96 = 0;
    arg0->unkE0 = (arg0->unkE0 & 0xFF3FFFFF) | 0x400000;
    arg0->unk28 -= 0x1F4;
}
