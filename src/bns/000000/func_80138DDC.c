#include "ctx.h"

typedef struct Struct8013C5C8 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Struct8013C5C8;

typedef struct Struct8013C5C0 {
    void (*unk0)(void);
    void *unk4;
} Struct8013C5C0;

typedef struct Struct80138DDC {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
} Struct80138DDC;

extern s32 func_80139950(s32);
extern void func_801397B8(void *, s32, s32);
extern void func_8013BA20(void *, void *, s32, s16 *);
extern void func_80137FE4(void);
extern Struct8013C5C0 D_8013C5C0;
extern Struct8013C5C8 D_8013C5C8;
extern u8 D_800E7DC0[];

typedef struct StructEC410 {
    u8 pad[0xC];
    s32 unkC;
    u8 pad2[0x70];
    u8 entries[1];
} StructEC410;

extern StructEC410 D_800EC410;

void func_80138DDC(Struct80138DDC *arg0, u16 *arg1) {
    void *temp_s0;
    s32 temp;

    temp_s0 = (void *)(arg1 + 2);
    temp = func_80139950(arg0->unk3);
    D_8013C5C0.unk0 = &func_80137FE4;
    D_8013C5C0.unk4 = temp_s0;
    func_801397B8(temp_s0, temp, 1);
    D_8013C5C8.unk0 = 0;
    D_8013C5C8.unk2 = *arg1 << 6;
    D_8013C5C8.unk4 = 2;
    D_8013C5C8.unk6 = 0;
    func_8013BA20(&D_800EC410.entries[D_800EC410.unkC * 0x4078], D_800E7DC0, temp, &D_8013C5C8.unk0);
}
