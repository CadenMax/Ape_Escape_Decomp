#include "ctx.h"
#include "monkey.h"

typedef struct UnkAEA20 {
    u32 unk0;
    u32 unk4;
} UnkAEA20;

extern Monkey *D_800B4DC8_curMonkey;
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

    temp = D_800AEC40 + D_800B4DC8_curMonkey->id;
    if ((temp % 3) == 0 && func_800405E4(1) != 0) {
        if (func_800339AC() != 0 || ((D_800AEA20_monkeyActionInfo[D_800B4DC8_curMonkey->action].unk4 >> 6) & 1) == 0) {
            Monkey_QueueVoice_80033764(func_800356E0(), 0);
            func_80037570();
        } else {
            D_800B4DC8_curMonkey->unk79 = 1;
            func_80035800();
        }
        return;
    }

    if (func_8003518C() != 0) {
        mode = D_800B4DC8_curMonkey->action;
        if (D_800B4DC8_curMonkey->unk94 > 0) {
            if (D_800B4DC8_curMonkey->action == 0x1A || D_800B4DC8_curMonkey->action == 0x35) {
                func_80034F18(D_800B4DC8_curMonkey->nodeHistory[0], &sp10);
                func_80034F18(D_800B4DC8_curMonkey->nodeHistory[1], &sp20);
                D_800B4DC8_curMonkey->dest.vx = sp10.vx - sp20.vx;
                D_800B4DC8_curMonkey->dest.vz = sp10.vz - sp20.vz;
            }
        }
        Monkey_SelectNode_8003B094(1, 0);
        func_80037928();
        if (D_800B4DC8_curMonkey->action != 9) {
            func_8003C224();
        }
        if (D_800B4DC8_curMonkey->action != mode) {
            return;
        }
    }

    if (func_80033A5C() != 0) {
        if (func_80033C20() != 0) {
            if (D_800B4DC8_curMonkey->turnLeft > 0) {
                func_8003C588();
            }
        } else if (D_800B4DC8_curMonkey->unk94 > 0) {
            func_800300D0(&D_800B4DC8_curMonkey->mat, &D_800B4DC8_curMonkey->dir, &D_800B4DC8_curMonkey->dir);
            D_800B4DC8_curMonkey->unk94--;
        }
        if (D_800B4DC8_curMonkey->edgeFlags & 2) {
            D_800B4DC8_curMonkey->posY += D_800B4DC8_curMonkey->vel.vy;
        }
        D_800B4DC8_curMonkey->posX += D_800B4DC8_curMonkey->vel.vx;
        D_800B4DC8_curMonkey->posZ += D_800B4DC8_curMonkey->vel.vz;
    } else {
        func_80037928();
    }
}
