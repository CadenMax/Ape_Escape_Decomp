#include "ctx.h"

typedef struct {
    u16 x, y, z;
} Vec16_3;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Vec16;

typedef struct {
    char unk0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    char unk30[0x20];
    s32 unk50;
    char unk54[0x68];
    s32 unkBC;
    s32 unkC0;
    s32 unkC4;
    char unkC8[0x1A];
    u8 unkE2;
    char unkE3[0x41];
    s16 unk124;
    char unk126[0x32];
    s16 unk158;
    char unk15A[0xEE];
    u32 unk248;
} UnkPlayer;

extern UnkPlayer *D_800B4DB8;
extern UnkPlayer *D_800B4DC8_curMonkey;

extern s32 Monkey_QueueVoice_80033764(s32 a, s32 b);
extern s32 func_80033240(s32 a);
extern void Sound_PlaySEAt_80087AF8(s32, Vec16_3 *);
extern void func_8006B42C(Vec16 *arg0);
extern s32 func_80033C54(void);

void func_80035BF0(s16 arg0) {
    Vec16_3 sp10;
    Vec16 sp18;

    if (func_80033C54() == 0) {
        D_800B4DC8_curMonkey->unkBC = D_800B4DB8->unk24;
        D_800B4DC8_curMonkey->unkC0 = D_800B4DB8->unk28;
        D_800B4DC8_curMonkey->unkC4 = D_800B4DB8->unk2C;
    }
    func_80033240(arg0);
    if (arg0 == 0x30) {
        D_800B4DC8_curMonkey->unkE2 = 0x5A;
    } else {
        D_800B4DC8_curMonkey->unkE2 = 0x1E;
    }
    D_800B4DC8_curMonkey->unk124 = 0x78;
    D_800B4DC8_curMonkey->unk50 = 0;
    Monkey_QueueVoice_80033764(0x47, 3);
    if (((D_800B4DC8_curMonkey->unk248 >> 21) & 1) == 0) {
        sp10.x = D_800B4DC8_curMonkey->unk24;
        sp10.y = D_800B4DC8_curMonkey->unk28;
        sp10.z = D_800B4DC8_curMonkey->unk2C;
        Sound_PlaySEAt_80087AF8(0x4E, &sp10);
        D_800B4DC8_curMonkey->unk158 = 0x32;
        D_800B4DC8_curMonkey->unk248 |= 0x200000;
    }
    sp18.x = D_800B4DC8_curMonkey->unk24;
    sp18.y = D_800B4DC8_curMonkey->unk28 - 0x80;
    sp18.z = D_800B4DC8_curMonkey->unk2C;
    func_8006B42C(&sp18);
}
