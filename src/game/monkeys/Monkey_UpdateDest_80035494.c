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
} UVec;

typedef struct {
    u8 pad0[0x24];
    s32 posX;                           // 0x24 target posX (Player/RCCar posX)
    s32 posY;                           // 0x28 target posY (Player/RCCar posY)
    s32 posZ;                           // 0x2C target posZ (Player/RCCar posZ)
} Unk4DB8;

extern Monkey *D_800B4DC8_curMonkey;
extern Unk4DB8 *D_800B4DB8_monkeyTarget;
extern MonkeyNode *D_800B4DC0_monkeyNodes;

extern void Monkey_NodePos_80034F18(u16 arg0, UVec *arg1);
extern s32 Vec_DistanceXZV_8003475C(VECTOR *, VECTOR *);
extern s32 Vec_Distance_800346A4(VECTOR *, VECTOR *);

void Monkey_UpdateDest_80035494(void) {
    VECTOR nodePos;
    VECTOR pos;

    if (D_800B4DC8_curMonkey->action != 0x1E || (D_800B4DC8_curMonkey->flags.b[3] & 1)) {
        if (D_800B4DC0_monkeyNodes[D_800B4DC8_curMonkey->nodeHistory[0]].flags & 0x40) {
            D_800B4DC8_curMonkey->dest.vx = D_800B4DB8_monkeyTarget->posX;
            D_800B4DC8_curMonkey->dest.vy = 0;
            D_800B4DC8_curMonkey->dest.vz = D_800B4DB8_monkeyTarget->posZ;
        } else {
            Monkey_NodePos_80034F18(D_800B4DC8_curMonkey->nodeHistory[0], (UVec *)&nodePos);
            D_800B4DC8_curMonkey->dest = nodePos;
            pos.vx = D_800B4DC8_curMonkey->posX;
            pos.vy = D_800B4DC8_curMonkey->posY;
            pos.vz = D_800B4DC8_curMonkey->posZ;

            if ((D_800B4DC8_curMonkey->edgeFlags & 2) && D_800B4DC8_curMonkey->action == 9 && D_800B4DC8_curMonkey->climbDir == 1) {
                pos.vy -= 0xC8;
            }
        }
    }

    D_800B4DC8_curMonkey->destDist = Vec_DistanceXZV_8003475C(&pos, &D_800B4DC8_curMonkey->dest);
    D_800B4DC8_curMonkey->destDist3D = Vec_Distance_800346A4(&pos, &D_800B4DC8_curMonkey->dest);
}
