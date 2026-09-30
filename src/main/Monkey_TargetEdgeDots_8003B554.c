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
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
    u8 pad2[0xC4];
    u16 unkF2;
    u16 unkF4;
} Actor;

extern Actor *D_800B4DB8_monkeyTarget;
extern Monkey *D_800B4DC8_curMonkey;
extern void Monkey_NodePos_80034F18(u16 arg0, UVec *arg1);
extern s16 Vec_DotXZ_800348EC(Vec3s *a, Vec3s *b);

// Vec_DotXZ of (to target) with (to nodeHistory[0]) and with (to nodeHistory[1]); outputs for Monkey_AvoidTargetEdge.
void Monkey_TargetEdgeDots_8003B554(s16 *arg0, s16 *arg1) {
    Vec3s sp10;
    Vec3s sp18;
    UVec sp20;

    sp18.x = D_800B4DB8_monkeyTarget->unk24 - D_800B4DC8_curMonkey->posX;
    sp18.y = D_800B4DB8_monkeyTarget->unk28 - D_800B4DC8_curMonkey->posY;
    sp18.z = D_800B4DB8_monkeyTarget->unk2C - D_800B4DC8_curMonkey->posZ;

    Monkey_NodePos_80034F18(D_800B4DC8_curMonkey->nodeHistory[0], &sp20);
    sp10.x = sp20.vx - D_800B4DC8_curMonkey->posX;
    sp10.y = sp20.vy - D_800B4DC8_curMonkey->posY;
    sp10.z = sp20.vz - D_800B4DC8_curMonkey->posZ;
    *arg0 = Vec_DotXZ_800348EC(&sp18, &sp10);

    Monkey_NodePos_80034F18(D_800B4DC8_curMonkey->nodeHistory[1], &sp20);
    sp10.x = sp20.vx - D_800B4DC8_curMonkey->posX;
    sp10.y = sp20.vy - D_800B4DC8_curMonkey->posY;
    sp10.z = sp20.vz - D_800B4DC8_curMonkey->posZ;
    *arg1 = Vec_DotXZ_800348EC(&sp18, &sp10);
}
