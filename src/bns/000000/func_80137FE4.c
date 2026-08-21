#include "ctx.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
} Struct80137FE4Arg0;

typedef struct {
    void *unk0;
    void *unk4;
} Struct8013C5C0;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Struct8013C5C8;

typedef struct {
    u8 unk0[0x4078];
} EntryEC410;

typedef struct {
    u8 unk0[0xC];
    s32 unkC;
    u8 unk10[0x70];
    EntryEC410 entries[1];
} Struct800EC410;

extern Struct800EC410 D_800EC410;
extern Struct8013C5C0 D_8013C5C0;
extern Struct8013C5C8 D_8013C5C8;
extern u8 D_800E7DC0[];

extern s32 func_80139950(s32);
extern void func_801397B8(void *, s32, s32);
extern void func_8013BA20(void *, void *, s32, void *);

void func_80137FE4(Struct80137FE4Arg0 *arg0, void *arg1) {
    s32 temp;

    temp = func_80139950(arg0->unk3);
    D_8013C5C0.unk0 = (void *)func_80137FE4;
    D_8013C5C0.unk4 = arg1;
    func_801397B8(arg1, temp, 1);
    D_8013C5C8.unk0 = 0;
    D_8013C5C8.unk2 = 0;
    D_8013C5C8.unk4 = 2;
    D_8013C5C8.unk6 = 0;
    func_8013BA20(&D_800EC410.entries[D_800EC410.unkC], D_800E7DC0, temp, &D_8013C5C8);
}
