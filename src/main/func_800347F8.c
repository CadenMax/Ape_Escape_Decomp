#include "ctx.h"

typedef struct {
    char pad0[0x24];
    u16 unk24;
    char pad1[0x2];
    u16 unk28;
    char pad2[0x2];
    u16 unk2C;
    char pad3[0x3A];
    u16 unk68;
    u16 unk6A;
    u16 unk6C;
    char pad4[0x4E];
    u16 unkBC;
    char pad5[0x2];
    u16 unkC0;
    char pad6[0x2];
    u16 unkC4;
} UnkStruct;

extern UnkStruct *D_800B4DC8_curMonkey;
extern void func_80030200(void *arg0, void *arg1, s32 arg2);

void func_800347F8(void) {
    u16 temp_a1;
    s32 temp_a2;
    void *temp_a0;

    temp_a1 = D_800B4DC8_curMonkey->unk28;
    D_800B4DC8_curMonkey->unk68 = (s16) (D_800B4DC8_curMonkey->unkBC - D_800B4DC8_curMonkey->unk24);
    temp_a2 = D_800B4DC8_curMonkey->unk2C;
    D_800B4DC8_curMonkey->unk6A = (s16) (D_800B4DC8_curMonkey->unkC0 - temp_a1);
    D_800B4DC8_curMonkey->unk6C = (s16) (D_800B4DC8_curMonkey->unkC4 - temp_a2);
    temp_a0 = (char *)D_800B4DC8_curMonkey + 0x68;
    func_80030200(temp_a0, temp_a0, temp_a2);
}
