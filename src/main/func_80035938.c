#include "ctx.h"

typedef struct UnkB4DC8 {
    char pad0[0x18];
    s32 unk18;
    char pad1C[0x78 - 0x1C];
    u8 unk78;
    char pad79[0x16C - 0x79];
    s32 unk16C;
    char pad170[0x242 - 0x170];
    s16 unk242;
    s16 unk244;
    s16 unk246;
    u8 unk248;
} UnkB4DC8;

typedef struct UnkB4DD4 {
    char pad0[0x1C];
    s32 unk1C;
} UnkB4DD4;

typedef struct UnkEC410 {
    char pad0[0x81C0];
    s32 unk81C0;
    char pad81C4[0x8248 - 0x81C4];
    s32 unk8248;
} UnkEC410;

extern UnkB4DC8 *D_800B4DC8_curMonkey;
extern UnkB4DD4 *D_800B4DD4;
extern UnkEC410 D_800EC410;

extern void func_80034C28(s16, s16 *, s16 *, s16 *, s16 *);
extern void func_80036BF0(s16);
extern void func_800331D0(void);

void func_80035938(s16 arg0) {
    s16 sp18;
    UnkB4DC8 *p;

    D_800B4DC8_curMonkey->unk78 = 0x32;
    func_80034C28(arg0, &D_800B4DC8_curMonkey->unk242, &sp18, &D_800B4DC8_curMonkey->unk244, &D_800B4DC8_curMonkey->unk246);
    p = D_800B4DC8_curMonkey;
    p->unk18 = D_800EC410.unk81C0;
    p->unk16C = D_800EC410.unk8248 + D_800B4DD4->unk1C;
    p->unk248 = 0;
    func_80036BF0(sp18);
    func_800331D0();
}
