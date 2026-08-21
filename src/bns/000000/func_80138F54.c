#include "ctx.h"

typedef struct Struct8013C5C8 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Struct8013C5C8;

typedef struct Struct8013C5C0 {
    void *unk0;
    void *unk4;
} Struct8013C5C0;

typedef struct UnkEntryEC410 {
    u8 unk0[0x4078];
} UnkEntryEC410;

typedef struct UnkEC410 {
    u8 unk0[0xC];
    s32 unkC;
    u8 unk10[0x70];
    UnkEntryEC410 entries[1];
} UnkEC410;

typedef struct UnkArg80138F54 {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
} UnkArg80138F54;

extern s32 func_80139950(s32);
extern void func_8013BA20(void *, void *, s32, void *);
extern void func_80139888(void *, s32);
extern void func_8013864C(void);
extern Struct8013C5C0 D_8013C5C0;
extern Struct8013C5C8 D_8013C5C8;
extern u8 D_800E7DC0[];
extern UnkEC410 D_800EC410;

void func_80138F54(UnkArg80138F54 *arg0, u16 *arg1) {
    s32 temp;
    void *ptr;

    ptr = arg1 + 2;
    temp = func_80139950(arg0->unk3);
    D_8013C5C0.unk0 = (void *)func_8013864C;
    D_8013C5C0.unk4 = ptr;
    func_80139888(ptr, temp);
    D_8013C5C8.unk0 = 0;
    D_8013C5C8.unk2 = *arg1 << 6;
    D_8013C5C8.unk4 = 2;
    D_8013C5C8.unk6 = 0;
    func_8013BA20(&D_800EC410.entries[D_800EC410.unkC], D_800E7DC0, temp, &D_8013C5C8);
}
