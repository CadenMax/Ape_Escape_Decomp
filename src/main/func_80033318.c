#include "ctx.h"

typedef struct {
    u8 pad0[0x24];
    s32 unk24;
    u8 pad28[0x7A - 0x28];
    u8 unk7A;
    u8 pad7B[0xF4 - 0x7B];
    u16 unkF4;
    u8 padF6[0x250 - 0xF6];
} Monkey;

typedef struct {
    s32 unk0;
    u8 pad4[0xC];
    u16 unk10;
    u8 pad12[6];
} Entry18;

typedef struct {
    u8 pad0[0x8174];
    u8 unk8174[8];
} D_800EC410_t;

extern Entry18 *D_800B4DC0;
extern Monkey *D_800B4DC8_curMonkey;
extern Monkey D_800E55C0_monkeys[8];
extern D_800EC410_t D_800EC410;

extern void func_80052CC0(s16, s32);
extern void func_80052D24(s16, s32 *);
extern void func_80033240(s32);

void func_80033318(void) {
    s32 i;

    for (i = 0; i < 8; i++) {
        D_800B4DC8_curMonkey = &D_800E55C0_monkeys[i];
        if (D_800EC410.unk8174[i] == 4) {
            D_800E55C0_monkeys[i].unk7A = 0;
        } else {
            D_800E55C0_monkeys[i].unk7A = D_800EC410.unk8174[i];
        }
        if (D_800B4DC0[D_800B4DC8_curMonkey->unkF4].unk0 & 0x400) {
            if (D_800B4DC8_curMonkey->unk7A == 2) {
                func_80052CC0((s16)D_800B4DC0[D_800B4DC8_curMonkey->unkF4].unk10 / 100, 4);
            } else if (D_800B4DC8_curMonkey->unk7A == 5) {
                func_80052CC0((s16)D_800B4DC0[D_800B4DC8_curMonkey->unkF4].unk10 / 100, 4);
                D_800B4DC8_curMonkey->unk7A = 0;
                func_80052D24((s16)D_800B4DC0[D_800B4DC8_curMonkey->unkF4].unk10 / 100, &D_800B4DC8_curMonkey->unk24);
                func_80033240(0x2B);
            }
        }
    }
}
