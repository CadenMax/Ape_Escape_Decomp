#include "ctx.h"
#include "monkey.h"

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

typedef struct {
    u16 vx;
    s16 vxh;
    u16 vy;
    s16 vyh;
    u16 vz;
    s16 vzh;
    long pad;
} UVec;

typedef struct {
    u8 pad0[0x24];
    u16 posX;                           // 0x24 target posX (low 16 bits of Player/RCCar posX)
    u16 unk26;
    u16 posY;                           // 0x28 target posY (low 16 bits of Player/RCCar posY)
    u16 unk2A;
    u16 posZ;                           // 0x2C target posZ (low 16 bits of Player/RCCar posZ)
    u8 pad2[0xC4];
    u16 unkF2;
    u16 unkF4;
} Actor;

extern Actor *D_800B4DB8_monkeyTarget;
extern Monkey *D_800B4DC8_curMonkey;
extern void Monkey_NodePos_80034F18(u16 arg0, UVec *arg1);
extern s16 Vec_DotXZ_800348EC(Vec3s *a, Vec3s *b);

// Vec_DotXZ of (to target) with (to nodeHistory[0]) and with (to nodeHistory[1]); outputs for Monkey_AvoidTargetEdge.
void Monkey_TargetEdgeDots_8003B554(s16 *dot0, s16 *dot1) {
    Vec3s toNode;
    Vec3s toTarget;
    UVec nodePos;

    toTarget.x = D_800B4DB8_monkeyTarget->posX - D_800B4DC8_curMonkey->posX;
    toTarget.y = D_800B4DB8_monkeyTarget->posY - D_800B4DC8_curMonkey->posY;
    toTarget.z = D_800B4DB8_monkeyTarget->posZ - D_800B4DC8_curMonkey->posZ;

    Monkey_NodePos_80034F18(D_800B4DC8_curMonkey->nodeHistory[0], &nodePos);
    toNode.x = nodePos.vx - D_800B4DC8_curMonkey->posX;
    toNode.y = nodePos.vy - D_800B4DC8_curMonkey->posY;
    toNode.z = nodePos.vz - D_800B4DC8_curMonkey->posZ;
    *dot0 = Vec_DotXZ_800348EC(&toTarget, &toNode);

    Monkey_NodePos_80034F18(D_800B4DC8_curMonkey->nodeHistory[1], &nodePos);
    toNode.x = nodePos.vx - D_800B4DC8_curMonkey->posX;
    toNode.y = nodePos.vy - D_800B4DC8_curMonkey->posY;
    toNode.z = nodePos.vz - D_800B4DC8_curMonkey->posZ;
    *dot1 = Vec_DotXZ_800348EC(&toTarget, &toNode);
}
