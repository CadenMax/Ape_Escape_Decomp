#include "ctx.h"

typedef struct UnkAEA20 {
    u32 unk0;
    u32 unk4;
} UnkAEA20;

typedef struct Unk4DC8 {
    char pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    char pad30[0x40];
    s16 unk70;
    s16 unk72;
    s16 unk74;
    char pad76[2];
    u8 unk78;
    u8 unk79;
    char pad7A[2];
    u8 unk7C;
    char pad7D[0x17];
    s16 unk94;
    char pad96[6];
    s32 unk9C;
    char padA0[0x1C];
    s32 unkBC;
    char padC0[4];
    s32 unkC4;
    char padC8[0x2A];
    u16 unkF2;
    u16 unkF4;
    char padF6[0x2A];
    s16 unk120;
    char pad122[0x106];
    u32 unk228;
} Unk4DC8;

extern Unk4DC8 *D_800B4DC8_curMonkey;
extern u32 D_800AEC40;
extern UnkAEA20 D_800AEA20_monkeyActionInfo[];

extern s32 Monkey_QueueVoice_80033764(s32 a, s32 b);
extern void func_80034F18(u16 arg0, VECTOR *arg1);
extern s32 func_80033C20(void);
extern void func_80037570(void);
extern void func_80037928(void);
extern s32 func_80033A5C(void);
extern s32 func_800405E4(s32 a);
extern s32 func_800339AC(void);
extern s32 func_800356E0(void);
extern void func_80035800(void);
extern void Monkey_SelectNode_8003B094(s32, s32);
extern s32 func_8003518C(void);
extern void func_8003C224(void);
extern void func_8003C588(void);
extern void func_800300D0(void *a, void *b, void *c);

void func_8003D9F4(void) {
    VECTOR sp10;
    VECTOR sp20;
    u32 temp;
    s32 mode;

    temp = D_800AEC40 + D_800B4DC8_curMonkey->unk7C;
    if ((temp % 3) == 0 && func_800405E4(1) != 0) {
        if (func_800339AC() != 0 || ((D_800AEA20_monkeyActionInfo[D_800B4DC8_curMonkey->unk78].unk4 >> 6) & 1) == 0) {
            Monkey_QueueVoice_80033764(func_800356E0(), 0);
            func_80037570();
        } else {
            D_800B4DC8_curMonkey->unk79 = 1;
            func_80035800();
        }
        return;
    }

    if (func_8003518C() != 0) {
        mode = D_800B4DC8_curMonkey->unk78;
        if (D_800B4DC8_curMonkey->unk94 > 0) {
            if (D_800B4DC8_curMonkey->unk78 == 0x1A || D_800B4DC8_curMonkey->unk78 == 0x35) {
                func_80034F18(D_800B4DC8_curMonkey->unkF2, &sp10);
                func_80034F18(D_800B4DC8_curMonkey->unkF4, &sp20);
                D_800B4DC8_curMonkey->unkBC = sp10.vx - sp20.vx;
                D_800B4DC8_curMonkey->unkC4 = sp10.vz - sp20.vz;
            }
        }
        Monkey_SelectNode_8003B094(1, 0);
        func_80037928();
        if (D_800B4DC8_curMonkey->unk78 != 9) {
            func_8003C224();
        }
        if (D_800B4DC8_curMonkey->unk78 != mode) {
            return;
        }
    }

    if (func_80033A5C() != 0) {
        if (func_80033C20() != 0) {
            if (D_800B4DC8_curMonkey->unk120 > 0) {
                func_8003C588();
            }
        } else if (D_800B4DC8_curMonkey->unk94 > 0) {
            func_800300D0((u8 *)D_800B4DC8_curMonkey + 0x9C, (u8 *)D_800B4DC8_curMonkey + 0x60, (u8 *)D_800B4DC8_curMonkey + 0x60);
            D_800B4DC8_curMonkey->unk94--;
        }
        if (D_800B4DC8_curMonkey->unk228 & 2) {
            D_800B4DC8_curMonkey->unk28 += D_800B4DC8_curMonkey->unk72;
        }
        D_800B4DC8_curMonkey->unk24 += D_800B4DC8_curMonkey->unk70;
        D_800B4DC8_curMonkey->unk2C += D_800B4DC8_curMonkey->unk74;
    } else {
        func_80037928();
    }
}
