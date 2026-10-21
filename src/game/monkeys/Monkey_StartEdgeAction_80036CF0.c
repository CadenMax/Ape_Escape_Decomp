#include "ctx.h"
#include "monkey.h"

extern Monkey *D_800B4DC8_curMonkey;
extern MonkeyNode *D_800B4DC0_monkeyNodes;

extern void Monkey_StartHiddenMove_80035A10(void);
extern void Monkey_StartFly_8003583C(void);
extern void Monkey_StartEdgeMove1A_80035FDC(void);
extern void Monkey_StartEdgeMove35_80035FAC(void);
extern s32 Monkey_SetAction_80033240(s32 a);
extern void Monkey_StartEdgeMove09_8003603C(void);
extern u16 Monkey_Rand_80032E50(void);
extern void Monkey_StartSwim_80035F3C(void);
extern void Monkey_StartSwimTurning_80035F74(void);
extern void Monkey_StartJump_80035A9C(void);
extern void Monkey_StartJumpPhased_80036984(void);
extern void Monkey_StartDash_800360F8(void);
extern void Monkey_StartDashBrake_8003614C(void);
extern s32 Monkey_StageKind368OrRoom46_80033A0C(void);
extern s32 Monkey_IsJumping_80033C54(void);

u8 Monkey_StartEdgeAction_80036CF0(void) {
    Monkey *p;
    u32 flags;
    u16 rnd;
    u8 ret;
    u8 c;

    p = D_800B4DC8_curMonkey;
    ret = 1;

    if ((p->flags.w >> 22) & 1) {
        return 0;
    }

    flags = p->edgeFlags;
    if (flags & 0x100) {
        Monkey_StartHiddenMove_80035A10();
    } else if ((flags & 0x800) && (D_800B4DC0_monkeyNodes[p->nodeHistory[1]].flags & 0x200)) {
        Monkey_StartFly_8003583C();
    } else {
        p = D_800B4DC8_curMonkey;
        flags = p->edgeFlags;
        if (flags & 0x20) {
            Monkey_StartEdgeMove1A_80035FDC();
        } else if (flags & 0x20000) {
            Monkey_StartEdgeMove35_80035FAC();
        } else if (flags & 8) {
            Monkey_SetAction_80033240(10);
        } else if (flags & 4) {
            Monkey_StartEdgeMove09_8003603C();
        } else if (flags & 0x10) {
            if (p->turnSteps <= 0) {
                rnd = Monkey_Rand_80032E50() % 100;
                if (rnd < 100) {
                    Monkey_StartSwim_80035F3C();
                } else {
                    Monkey_StartSwimTurning_80035F74();
                }
            } else {
                Monkey_StartSwimTurning_80035F74();
            }
        } else if (flags & 1) {
            Monkey_StartJump_80035A9C();
        } else if (flags & 0x10000) {
            Monkey_StartJumpPhased_80036984();
        } else if (flags & 0x800000) {
            Monkey_StartDash_800360F8();
        } else if ((flags & 0x1000000) && p->action == 0x3D) {
            Monkey_StartDashBrake_8003614C();
        } else {
            if (D_800B4DC8_curMonkey->action == 3 && Monkey_StageKind368OrRoom46_80033A0C() == 0) {
                rnd = Monkey_Rand_80032E50() % 100;
                if (rnd < 10 &&
                    (!(D_800B4DC0_monkeyNodes[D_800B4DC8_curMonkey->nodeHistory[0]].flags & 1) ||
                     !(D_800B4DC0_monkeyNodes[D_800B4DC8_curMonkey->nodeHistory[1]].flags & 1)) &&
                    (u32)(D_800B4DC8_curMonkey->destDist3D - 300) < 501) {
                    Monkey_StartJump_80035A9C();
                } else {
                    ret = 0;
                }
            } else {
                ret = 0;
            }
        }
    }

    if (ret != 0 && Monkey_IsJumping_80033C54() == 0) {
        c = D_800B4DC8_curMonkey->action;
        if (c != 9 && c != 0x1A && c != 0x35 &&
            !(D_800B4DC8_curMonkey->edgeFlags & 0x200) && Monkey_StageKind368OrRoom46_80033A0C() == 0) {
            D_800B4DC8_curMonkey->avoidNode = -1;
        }
    }

    return ret;
}
