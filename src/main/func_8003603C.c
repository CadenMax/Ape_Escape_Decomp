#include "ctx.h"

typedef struct UnkB4DC8 {
    u8 pad0[0x28];
    s32 unk28;
    u8 pad2C[0x78 - 0x2C];
    u8 unk78;
    u8 pad79[0x94 - 0x79];
    s16 unk94;
    u8 pad96[0xEC - 0x96];
    u16 unkEC;
    u8 padEE[0xF2 - 0xEE];
    s16 unkF2;
    s16 unkF4;
    u8 padF6[0x22E - 0xF6];
    u8 unk22E;
} UnkB4DC8;

extern UnkB4DC8 *D_800B4DC8_curMonkey;

extern s32 func_80033240(s32 a);
extern s32 func_80033A0C(void);
extern void func_80036BF0(s16);
extern void func_8003B8A0(s16, s16, s16 *);

void func_8003603C(void) {
    s16 sp10;

    D_800B4DC8_curMonkey->unk94 = 0;
    D_800B4DC8_curMonkey->unkEC = D_800B4DC8_curMonkey->unkF4;
    func_8003B8A0(D_800B4DC8_curMonkey->unkF4, D_800B4DC8_curMonkey->unkF2, &sp10);
    if ((((D_800B4DC8_curMonkey->unk78 == 0x1A) && (func_80033A0C() == 0)) || (D_800B4DC8_curMonkey->unk78 == 0x35)) && (D_800B4DC8_curMonkey->unk22E == 2)) {
        D_800B4DC8_curMonkey->unk28 += 0xC8;
    }
    func_80033240(9);
    func_80036BF0(sp10);
}
