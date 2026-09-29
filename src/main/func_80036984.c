#include "ctx.h"

typedef struct UnkEntry {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
} UnkEntry;

typedef struct Unk16C {
    u8 pad[0x110];
    u16 unk110;
    u16 unk112;
} Unk16C;

typedef struct UnkB4DC8 {
    u8 pad0[0x78];
    u8 unk78;
    u8 pad79[0xEC - 0x79];
    u16 unkEC;
    u8 padEE[0xF4 - 0xEE];
    u16 unkF4;
    u8 padF6[0x16C - 0xF6];
    void *unk16C;
    s16 unk170;
    s16 unk172;
} UnkB4DC8;

extern UnkB4DC8 *D_800B4DC8_curMonkey;

extern s32 Monkey_QueueVoice_80033764(s32 a, s32 b);
extern void func_800331D0(s32);
extern int func_80032EA4(void);
extern void func_800355FC(UnkB4DC8 *arg0);
extern void func_800364DC(void);
extern void func_80038F20(void);

s32 func_80036984(void) {
    UnkB4DC8 *p;
    s32 temp;
    Unk16C *q;

    p = D_800B4DC8_curMonkey;
    temp = p->unkF4;
    p->unk172 = 3;
    p->unk78 = 0x2C;
    p->unkEC = temp;
    func_800331D0(temp);

    q = (Unk16C *)D_800B4DC8_curMonkey->unk16C;
    D_800B4DC8_curMonkey->unk170 = (q->unk112 - q->unk110) + 1;
    func_800355FC(D_800B4DC8_curMonkey);
    func_800364DC();
    func_80038F20();
    Monkey_QueueVoice_80033764(0x44, 3);
    Monkey_QueueVoice_80033764(0x45,
                  ((UnkEntry *)D_800B4DC8_curMonkey->unk16C)[func_80032EA4()].unk2 -
                      ((UnkEntry *)D_800B4DC8_curMonkey->unk16C)[func_80032EA4()].unk0);
    return 1;
}
