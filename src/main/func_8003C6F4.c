#include "ctx.h"
#include "monkey.h"

typedef struct Unk16C {
    u16 unk0;
    u16 unk2;
    s32 unk4;
} Unk16C;

typedef struct UnkB4DB0 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u8 pad6[0x82];
} UnkB4DB0;

extern Monkey *D_800B4DC8_curMonkey;
extern UnkB4DB0 *D_800B4DB0;
extern u32 D_800AEC40;

extern s32 func_80032EA4(void);
extern void func_80038F20(void);
extern s32 func_80033240(s32);
extern s32 func_80033A0C(void);
extern s32 func_80033C20(void);
extern s32 func_80033A5C(void);
extern u8 Monkey_SelectNode_8003B094(s16, s16);
extern void func_80037570(void);
extern void func_80037928(void);
extern s32 func_800405E4(s32);
extern s32 func_800339AC(void);
extern s32 func_8003518C(void);
extern void func_8003C224(void);
extern void func_8003C588(void);
extern s32 func_80033C00(void);
extern s32 func_80036CF0(void);
extern s16 func_80037440(void);
extern void func_800342BC(s16);
extern s32 func_80033020(void);
extern void func_800300D0(s16 *, s16 *, s16 *);

void func_8003C6F4(void) {
    Monkey *p;
    s16 tmp;
    u8 c;
    s32 prev;

    c = D_800B4DC8_curMonkey->action;
    if (c == 3 || c == 8) {
        func_80038F20();
    }
    c = D_800B4DC8_curMonkey->action;
    if (((c == 0x24 || c == 8) &&
         ((Unk16C *)D_800B4DC8_curMonkey->animTable)[func_80032EA4()].unk0 == D_800B4DC8_curMonkey->animFrame - 10) ||
        ((c = D_800B4DC8_curMonkey->action, c == 0x1A || c == 0x35) &&
         D_800AEC40 % 300 != 0)) {
        if ((s16)func_800405E4(0) != 0) {
            D_800B4DC8_curMonkey->flags.b[1] = 0;
        } else {
            D_800B4DC8_curMonkey->flags.b[1]++;
        }
    }
    if (func_8003518C() != 0) {
        if (Monkey_SelectNode_8003B094(1, 1) != 0) {
            prev = D_800B4DC8_curMonkey->action;
            func_80037570();
            if (D_800B4DC8_curMonkey->action != 9 && func_80033C00() == 0) {
                func_8003C224();
            }
            if (D_800B4DC8_curMonkey->action != prev) {
                return;
            }
        } else {
            if (func_80033A0C() == 0 && D_800B4DC8_curMonkey->action != 9 &&
                func_80033C00() == 0) {
                c = D_800B4DC8_curMonkey->action;
                if (c != 0x3D && c != 0x1A && c != 0x35 &&
                    func_80033C20() == 0 && D_800B4DC8_curMonkey->targetDist >= 200) {
                    func_80033240(0);
                    return;
                }
            }
            Monkey_SelectNode_8003B094(0, 0);
            func_80036CF0();
            if (D_800B4DC8_curMonkey->action != 9 && func_80033C00() == 0) {
                func_8003C224();
            }
        }
    }
    if (func_80033A5C() != 0) {
        if (D_800AEC40 % 5 == 0 && func_800405E4(1) != 0) {
            Monkey_SelectNode_8003B094(0, 0);
            goto check;
        }
        if ((D_800B4DC8_curMonkey->animFrame - ((Unk16C *)D_800B4DC8_curMonkey->animTable)[func_80032EA4()].unk0) % 5 == 0 &&
            ((D_800B4DC8_curMonkey->flags.w >> 23) & 1) && D_800B4DC8_curMonkey->action == 8) {
            tmp = func_80037440();
            if (tmp != 100) {
                func_800342BC(tmp);
            }
        }
        if (func_80033C20() != 0) {
            if (D_800B4DC8_curMonkey->turnLeft > 0) {
                func_8003C588();
            }
        } else {
            p = D_800B4DC8_curMonkey;
            if (p->unk94 > 0 && D_800B4DB0[p->id].unk4 != 0) {
                func_800300D0((s16 *)&p->mat, (s16 *)&p->dir, (s16 *)&p->dir);
                D_800B4DC8_curMonkey->unk94--;
            }
        }
        if (D_800B4DC8_curMonkey->edgeFlags & 2) {
            D_800B4DC8_curMonkey->posY += D_800B4DC8_curMonkey->vel.vy;
        }
        D_800B4DC8_curMonkey->posX += D_800B4DC8_curMonkey->vel.vx;
        D_800B4DC8_curMonkey->posZ += D_800B4DC8_curMonkey->vel.vz;
        return;
    }
    if (func_800405E4(0) != 0) {
        Monkey_SelectNode_8003B094(0, 0);
        func_80037570();
check:
        if (D_800B4DC8_curMonkey->action != 9 && func_80033C00() == 0) {
            func_8003C224();
        }
    } else if ((func_800339AC() == 0 &&
                D_800B4DC8_curMonkey->flags.b[1] >= func_80033020()) ||
               (func_800339AC() != 0 && D_800B4DC8_curMonkey->flags.b[1] != 0)) {
        D_800B4DC8_curMonkey->flags.b[1] = 0;
        func_80037928();
    } else {
        func_80037570();
    }
}
