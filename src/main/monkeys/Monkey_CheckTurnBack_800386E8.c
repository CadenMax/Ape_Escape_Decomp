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
    u16 posX;                           // 0x24 target posX (low 16 bits of Player/RCCar posX)
    u8 pad26[0x2C - 0x26];
    u16 posZ;                           // 0x2C target posZ (low 16 bits of Player/RCCar posZ)
    u8 pad2E[0x7B - 0x2E];
    u8 unk7B;
    u8 pad7C[0xEC - 0x7C];
    s16 unkEC;
    u8 padEE[0xF2 - 0xEE];
    u16 unkF2;
    u16 unkF4;
} Struct386E8;

extern Monkey *D_800B4DC8_curMonkey;
extern Struct386E8 *D_800B4DB8_monkeyTarget;
extern MonkeyNode *D_800B4DC0_monkeyNodes;

extern void Monkey_NodePos_80034F18(u16 arg0, UVec2 *arg1);
extern s32 Monkey_StageKind368OrRoom46_80033A0C(void);
extern s32 Monkey_InRoom29_35_43_800339AC(void);
extern s32 Monkey_HasLink_80038628(s16, s16);
extern s32 Monkey_ReverseEdge_800386B4(void);
extern s16 Vec_DotXZ_800348EC(Vec3s2 *a, Vec3s2 *b);
extern s32 Monkey_RoomConeAngle_80037D8C(void);
extern s32 Monkey_AvoidConeAngle_80037E0C(void);
extern s32 Monkey_IgnoreTargetDir_80032F44(Monkey *arg0);
extern s32 func_8002FC40(s32 arg0);

s32 Monkey_CheckTurnBack_800386E8(void) {
    Vec3s2 toTarget;
    Vec3s2 toNode;
    UVec2 nodePos;
    Monkey *m;
    s32 cone;
    u16 node0;
    u16 node1;
    u8 slot;

    if (Monkey_StageKind368OrRoom46_80033A0C() != 0) {
        return 1;
    }
    m = D_800B4DC8_curMonkey;
    if (m->nodeHistory[0] == m->avoidNode) {
        Monkey_ReverseEdge_800386B4();
        return 1;
    }
    if (m->nodeHistory[1] == m->avoidNode) {
        return 1;
    }
    if (Monkey_HasLink_80038628(m->nodeHistory[0], m->nodeHistory[1]) == 0) {
        return 1;
    }
    if (Monkey_HasLink_80038628(D_800B4DC8_curMonkey->nodeHistory[1], D_800B4DC8_curMonkey->nodeHistory[0]) == 0) {
        return Monkey_ReverseEdge_800386B4();
    }
    if (Monkey_InRoom29_35_43_800339AC() != 0) {
        cone = Monkey_RoomConeAngle_80037D8C();
    } else {
        cone = Monkey_AvoidConeAngle_80037E0C();
    }
    toTarget.x = D_800B4DB8_monkeyTarget->posX - D_800B4DC8_curMonkey->posX;
    toTarget.y = 0;
    toTarget.z = D_800B4DB8_monkeyTarget->posZ - D_800B4DC8_curMonkey->posZ;
    node0 = D_800B4DC8_curMonkey->nodeHistory[0];
    slot = D_800B4DC8_curMonkey->nearSlot;
    node1 = D_800B4DC8_curMonkey->nodeHistory[1];
    if (D_800B4DC0_monkeyNodes[node0].goalField[slot] < D_800B4DC0_monkeyNodes[node1].goalField[slot]) {
        Monkey_NodePos_80034F18(node1, &nodePos);
        toNode.x = nodePos.vx - D_800B4DC8_curMonkey->posX;
        toNode.y = 0;
        toNode.z = nodePos.vz - D_800B4DC8_curMonkey->posZ;
        if (Monkey_IgnoreTargetDir_80032F44(D_800B4DC8_curMonkey) != 0) {
            Monkey_ReverseEdge_800386B4();
            return 1;
        }
        if (Vec_DotXZ_800348EC(&toTarget, &toNode) < func_8002FC40(cone)) {
            Monkey_ReverseEdge_800386B4();
            return 1;
        }
    } else {
        Monkey_NodePos_80034F18(node0, &nodePos);
        toNode.x = nodePos.vx - D_800B4DC8_curMonkey->posX;
        toNode.y = 0;
        toNode.z = nodePos.vz - D_800B4DC8_curMonkey->posZ;
        if (Monkey_IgnoreTargetDir_80032F44(D_800B4DC8_curMonkey) != 0 || Vec_DotXZ_800348EC(&toTarget, &toNode) < func_8002FC40(cone)) {
            return 1;
        }
    }
    return 0;
}
