#include "ctx.h"

typedef struct {
    u8 pad0[0x78];
    u8 unk78;
    u8 pad79;
    u8 unk7A;
    u8 pad7B[0xF4 - 0x7B];
    u16 unkF4;
    u8 padF6[0x250 - 0xF6];
} Monkey;

typedef struct {
    s32 unk0;
    u8 pad4[0x14];
} Entry18;

typedef struct {
    u8 pad0[0x8174];
    u8 unk8174[8];
} D_800EC410_t;

extern s16 D_800AEC48;
extern u8 D_800B4DB4;
extern Entry18 *D_800B4DC0;
extern Monkey *D_800B4DC8_curMonkey;
extern Monkey D_800E55C0_monkeys[8];
extern D_800EC410_t D_800EC410;

void func_800334E8(void) {
    s32 i;
    u8 v;

    for (i = 0; i < 8; i++) {
        D_800B4DC8_curMonkey = &D_800E55C0_monkeys[i];
        if (D_800AEC48 == 0 || D_800B4DB4 != 0) {
            D_800EC410.unk8174[i] = 0;
        } else if (D_800E55C0_monkeys[i].unk7A == 4 && (D_800B4DC0[D_800E55C0_monkeys[i].unkF4].unk0 & 0x400) && D_800E55C0_monkeys[i].unk78 == 0x2B) {
            D_800EC410.unk8174[i] = 5;
        } else if (D_800B4DC8_curMonkey->unk7A == 1) {
            D_800EC410.unk8174[i] = 0;
        } else if (D_800B4DC8_curMonkey->unk7A == 3) {
            D_800EC410.unk8174[i] = 2;
        } else {
            D_800EC410.unk8174[i] = D_800E55C0_monkeys[i].unk7A;
        }
    }
}
