#include "ctx.h"
#include "monkey.h"

typedef struct {
    u16 vx;
    s16 vxh;
    u16 vy;
    s16 vyh;
    u16 vz;
    s16 vzh;
    long pad;
} UVec2;

typedef struct Vec3s2 {
    s16 x;
    s16 y;
    s16 z;
} Vec3s2;

typedef struct Struct386E8 {
    u8 pad0[0x24];
    u16 unk24;
    u8 pad26[0x2C - 0x26];
    u16 unk2C;
    u8 pad2E[0x7B - 0x2E];
    u8 unk7B;
    u8 pad7C[0xEC - 0x7C];
    s16 unkEC;
    u8 padEE[0xF2 - 0xEE];
    u16 unkF2;
    u16 unkF4;
} Struct386E8;

typedef struct Struct386E8B {
    u8 pad0[0x14];
    u8 unk14[4];
} Struct386E8B;

extern Monkey *D_800B4DC8_curMonkey;
extern Struct386E8 *D_800B4DB8_monkeyTarget;
extern Struct386E8B *D_800B4DC0_monkeyNodes;

extern void Monkey_NodePos_80034F18(u16 arg0, UVec2 *arg1);
extern s32 func_80033A0C(void);
extern s32 func_800339AC(void);
extern s32 Monkey_HasLink_80038628(s16, s16);
extern s32 Monkey_ReverseEdge_800386B4(void);
extern s16 Vec_DotXZ_800348EC(Vec3s2 *a, Vec3s2 *b);
extern s32 Monkey_RoomConeAngle_80037D8C(void);
extern s32 Monkey_AvoidConeAngle_80037E0C(void);
extern s32 Monkey_IgnoreTargetDir_80032F44(Monkey *arg0);
extern s32 func_8002FC40(s32 arg0);

s32 Monkey_CheckTurnBack_800386E8(void) {
    Vec3s2 sp10;
    Vec3s2 sp18;
    UVec2 sp20;
    Monkey *p;
    s32 var_s0;
    u16 f2;
    u16 f4;
    u8 idx;

    if (func_80033A0C() != 0) {
        return 1;
    }
    p = D_800B4DC8_curMonkey;
    if (p->nodeHistory[0] == p->avoidNode) {
        Monkey_ReverseEdge_800386B4();
        return 1;
    }
    if (p->nodeHistory[1] == p->avoidNode) {
        return 1;
    }
    if (Monkey_HasLink_80038628(p->nodeHistory[0], p->nodeHistory[1]) == 0) {
        return 1;
    }
    if (Monkey_HasLink_80038628(D_800B4DC8_curMonkey->nodeHistory[1], D_800B4DC8_curMonkey->nodeHistory[0]) == 0) {
        return Monkey_ReverseEdge_800386B4();
    }
    if (func_800339AC() != 0) {
        var_s0 = Monkey_RoomConeAngle_80037D8C();
    } else {
        var_s0 = Monkey_AvoidConeAngle_80037E0C();
    }
    sp10.x = D_800B4DB8_monkeyTarget->unk24 - D_800B4DC8_curMonkey->posX;
    sp10.y = 0;
    sp10.z = D_800B4DB8_monkeyTarget->unk2C - D_800B4DC8_curMonkey->posZ;
    f2 = D_800B4DC8_curMonkey->nodeHistory[0];
    idx = D_800B4DC8_curMonkey->nearSlot;
    f4 = D_800B4DC8_curMonkey->nodeHistory[1];
    if (D_800B4DC0_monkeyNodes[f2].unk14[idx] < D_800B4DC0_monkeyNodes[f4].unk14[idx]) {
        Monkey_NodePos_80034F18(f4, &sp20);
        sp18.x = sp20.vx - D_800B4DC8_curMonkey->posX;
        sp18.y = 0;
        sp18.z = sp20.vz - D_800B4DC8_curMonkey->posZ;
        if (Monkey_IgnoreTargetDir_80032F44(D_800B4DC8_curMonkey) != 0) {
            Monkey_ReverseEdge_800386B4();
            return 1;
        }
        if (Vec_DotXZ_800348EC(&sp10, &sp18) < func_8002FC40(var_s0)) {
            Monkey_ReverseEdge_800386B4();
            return 1;
        }
    } else {
        Monkey_NodePos_80034F18(f2, &sp20);
        sp18.x = sp20.vx - D_800B4DC8_curMonkey->posX;
        sp18.y = 0;
        sp18.z = sp20.vz - D_800B4DC8_curMonkey->posZ;
        if (Monkey_IgnoreTargetDir_80032F44(D_800B4DC8_curMonkey) != 0 || Vec_DotXZ_800348EC(&sp10, &sp18) < func_8002FC40(var_s0)) {
            return 1;
        }
    }
    return 0;
}
