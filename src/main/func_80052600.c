#include "ctx.h"

typedef struct StructG StructG;

typedef struct StructB {
    u8 unk0[0x10];
    StructG *unk10;
    u8 unk14[0xC];
    u8 unk20;
    u8 unk21[0xFF];
} StructB;

typedef struct UnkStruct80051EB8 {
    u8 pad0[0x50];
    u16 unk50;
    u8 pad52[0x5E - 0x52];
    s16 unk5E;
    u8 pad60[0xCC - 0x60];
    u8 unkCC;
    u8 padCD[0xE0 - 0xCD];
    s32 unkE0;
} UnkStruct80051EB8;

extern void func_80051E54(UnkStruct80051EB8 *);
extern StructB *func_800721D0(s32 arg0);
extern void func_8005242C(UnkStruct80051EB8 *, StructB *);
extern s32 func_800525C0(UnkStruct80051EB8 *, StructB *);

void func_80052600(UnkStruct80051EB8 *arg0) {
    StructB *temp;

    temp = func_800721D0(arg0->unk50 & 0xFFF);
    func_8005242C(arg0, temp);
    if (func_800525C0(arg0, temp) != 0) {
        func_80051E54(arg0);
    }
}
