#include "ctx.h"

typedef struct UnkArg801382D4 {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
} UnkArg801382D4;

typedef struct UnkEntryEC410 {
    u8 unk0[0x4078];
} UnkEntryEC410;

typedef struct StructEC410 {
    u8 unk0[0xC];
    s32 unkC;
    u8 unk10[0x70];
    UnkEntryEC410 entries[1];
} StructEC410;

typedef struct Struct8013C5C0 {
    void (*unk0)();
    s32 unk4;
} Struct8013C5C0;

typedef struct Struct8013C5C8 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Struct8013C5C8;

extern StructEC410 D_800EC410;
extern u8 D_800E7DC0[];
extern Struct8013C5C0 D_8013C5C0;
extern Struct8013C5C8 D_8013C5C8;

extern s32 func_80139950(s32);
extern void func_801397B8(s32, s32, s32);
extern void func_8013BA20(void *, void *, s32, Struct8013C5C8 *);

void func_801382D4(UnkArg801382D4 *arg0, s32 arg1) {
    s32 temp;

    temp = func_80139950(arg0->unk3);
    D_8013C5C0.unk0 = func_801382D4;
    D_8013C5C0.unk4 = arg1;
    func_801397B8(arg1, temp, 0);
    D_8013C5C8.unk0 = 0;
    D_8013C5C8.unk2 = 0;
    D_8013C5C8.unk4 = 2;
    D_8013C5C8.unk6 = 0;
    func_8013BA20(&D_800EC410.entries[D_800EC410.unkC], &D_800E7DC0, temp, &D_8013C5C8);
}
