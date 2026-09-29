#include "ctx.h"

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
} UnkEntry;

typedef struct {
    u8 pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 pad30[0x78 - 0x30];
    u8 unk78;
    u8 pad79[0x96 - 0x79];
    s16 unk96;
    u8 pad98[0x128 - 0x98];
    u16 unk128;
    u16 unk12A;
    s32 unk12C;
    s32 unk130;
    s32 unk134;
    s32 unk138;
    s32 unk13C;
    s32 unk140;
    s32 unk144;
    u8 pad148[0x16C - 0x148];
    UnkEntry *unk16C;
    s16 unk170;
    s16 unk172;
} UnkB4DC8;

extern UnkB4DC8 *D_800B4DC8_curMonkey;

extern s32 Monkey_QueueVoice_80033764(s32 a, s32 b);
extern void func_800331D0();
extern int func_80032EA4(void);
extern void func_80038F20(void);
extern s32 func_800303E0(s32 a);

void func_80036A54(void) {
    s32 temp;

    D_800B4DC8_curMonkey->unk78 = 0x31;
    func_800331D0();

    D_800B4DC8_curMonkey->unk96 = 0;
    D_800B4DC8_curMonkey->unk172 = 7;
    D_800B4DC8_curMonkey->unk12C = D_800B4DC8_curMonkey->unk24;
    D_800B4DC8_curMonkey->unk130 = D_800B4DC8_curMonkey->unk28;
    D_800B4DC8_curMonkey->unk134 = D_800B4DC8_curMonkey->unk2C;

    D_800B4DC8_curMonkey->unk170 = (D_800B4DC8_curMonkey->unk16C[func_80032EA4()].unk2 -
                          D_800B4DC8_curMonkey->unk16C[func_80032EA4()].unk0) + 1;

    temp = func_800303E0(40000);
    D_800B4DC8_curMonkey->unk144 = 0;
    D_800B4DC8_curMonkey->unk13C = 0;
    D_800B4DC8_curMonkey->unk128 = temp / 10;
    D_800B4DC8_curMonkey->unk140 = D_800B4DC8_curMonkey->unk128 * 4;
    Monkey_QueueVoice_80033764(0x47, 3);
    func_80038F20();
}
