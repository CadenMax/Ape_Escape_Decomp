#include "ctx.h"

typedef struct {
    u8 unk0[0x812E];
    u16 unk812E;
    u8 unk8130[4];
    u8 unk8134;
    u8 unk8135[0x3F];
    u8 unk8174[8];
} Struct800EC410;

extern Struct800EC410 D_800EC410;
extern u8 D_800DFEC0[][24];
extern s16 D_800B3978;

extern s32 Level_FirstRoom_8009772C(s32);
extern s32 Room_Level_80010CC0(s32);
extern void func_8005ADB0(void);
extern void func_80096794(s32);
extern void func_80084980(void);
extern void func_80050B1C(void);

s32 func_800973C0(s32 arg0) {
    s16 i;
    s16 diff;

    if (arg0 == 0x45) {
        if (D_800EC410.unk8134 == 2) {
            func_8005ADB0();
            return 0;
        }
    }
    if (D_800EC410.unk812E == 0x45 && Level_FirstRoom_8009772C(Room_Level_80010CC0(arg0)) == arg0) {
        if (D_800EC410.unk8134 == 2) {
            func_80096794(arg0);
            return 0;
        }
        D_800B3978 = 1;
    } else if (D_800EC410.unk8134 == 2) {
        D_800B3978 = 0;
    } else {
        D_800B3978 = 1;
    }
    diff = arg0 - Level_FirstRoom_8009772C(Room_Level_80010CC0(arg0));
    for (i = 0; i < 8; i++) {
        D_800EC410.unk8174[i] = D_800DFEC0[diff][i];
    }
    func_80084980();
    func_80050B1C();
    return 0;
}
