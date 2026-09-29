#include "ctx.h"

typedef struct UnkF47F0 {
    u8 unk00[0x14];
    s16 unk14;
    s16 unk16;
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
} UnkF47F0;

typedef struct UnkVec {
    s16 unk0;
    s16 unk2;
    s16 unk4;
} UnkVec;

typedef struct UnkB4DC8 {
    u8 unk00[0x10];
    u8 *unk10;
    u8 unk14[0x66];
    u8 unk7A;
} UnkB4DC8;

extern UnkF47F0 D_800F47F0[];
extern UnkB4DC8 *D_800B4DC8_curMonkey;
extern void func_800300D0(UnkF47F0 *, void *, UnkVec *);

s32 func_80034E5C(u16 arg0, u16 arg1, UnkVec *arg2) {
    UnkF47F0 *temp;

    temp = &D_800F47F0[arg0];
    if ((D_800B4DC8_curMonkey == 0) || (D_800B4DC8_curMonkey->unk7A == 0)) {
        return 0;
    }
    func_800300D0(temp, D_800B4DC8_curMonkey->unk10 + arg1 * 8, arg2);
    arg2->unk0 += temp->unk14;
    arg2->unk2 += temp->unk18;
    arg2->unk4 += temp->unk1C;
    arg2->unk2 += 0xDC;
    return 1;
}
