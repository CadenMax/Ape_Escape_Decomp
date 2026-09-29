#include "ctx.h"

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
} UnkEntry;

typedef struct {
    u8 pad0[0x78];
    u8 unk78;
    u8 pad79[0xEC - 0x79];
    u16 unkEC;
    u8 padEE[0xF4 - 0xEE];
    u16 unkF4;
    u8 padF6[0x16C - 0xF6];
    UnkEntry *unk16C;
    s16 unk170;
    s16 unk172;
} UnkB4DC8;

extern UnkB4DC8 *D_800B4DC8_curMonkey;

extern s32 Monkey_QueueVoice_80033764(s32 a, s32 b);
extern void func_800331D0();
extern int func_80032EA4(void);
extern void func_800355FC(void);
extern void func_800364DC(void);
extern void func_80038F20(void);
extern s32 func_80033A0C(void);

s32 func_80035A9C(void) {
    UnkB4DC8 *p;

    p = D_800B4DC8_curMonkey;
    p->unk78 = 4;
    p->unkEC = p->unkF4;
    func_800331D0();
    D_800B4DC8_curMonkey->unk172 = 5;
    D_800B4DC8_curMonkey->unk170 = (D_800B4DC8_curMonkey->unk16C[func_80032EA4()].unk2 -
                          D_800B4DC8_curMonkey->unk16C[func_80032EA4()].unk0) + 1;
    func_800355FC();
    func_800364DC();
    func_80038F20();
    if (func_80033A0C() != 0) {
        Monkey_QueueVoice_80033764(0xB1, 0);
        Monkey_QueueVoice_80033764(0x11, 0);
        Monkey_QueueVoice_80033764(0x13, (D_800B4DC8_curMonkey->unk16C[func_80032EA4()].unk2 -
                             D_800B4DC8_curMonkey->unk16C[func_80032EA4()].unk0) - 1);
    } else {
        Monkey_QueueVoice_80033764(0x44, 3);
        Monkey_QueueVoice_80033764(0x45, (D_800B4DC8_curMonkey->unk16C[func_80032EA4()].unk2 -
                             D_800B4DC8_curMonkey->unk16C[func_80032EA4()].unk0) + 1);
    }
    return 1;
}
