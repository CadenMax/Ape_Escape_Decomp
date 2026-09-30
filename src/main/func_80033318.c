#include "ctx.h"
#include "monkey.h"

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
            D_800E55C0_monkeys[i].state = 0;
        } else {
            D_800E55C0_monkeys[i].state = D_800EC410.unk8174[i];
        }
        if (D_800B4DC0[D_800B4DC8_curMonkey->nodeHistory[1]].unk0 & 0x400) {
            if (D_800B4DC8_curMonkey->state == 2) {
                func_80052CC0((s16)D_800B4DC0[D_800B4DC8_curMonkey->nodeHistory[1]].unk10 / 100, 4);
            } else if (D_800B4DC8_curMonkey->state == 5) {
                func_80052CC0((s16)D_800B4DC0[D_800B4DC8_curMonkey->nodeHistory[1]].unk10 / 100, 4);
                D_800B4DC8_curMonkey->state = 0;
                func_80052D24((s16)D_800B4DC0[D_800B4DC8_curMonkey->nodeHistory[1]].unk10 / 100, &D_800B4DC8_curMonkey->posX);
                func_80033240(0x2B);
            }
        }
    }
}
