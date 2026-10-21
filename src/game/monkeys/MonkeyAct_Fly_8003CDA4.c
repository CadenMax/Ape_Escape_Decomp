#include "ctx.h"
#include "monkey.h"
#include "game.h"

#define MIN(a, b) (((a) < (b)) ? (a) : (b))

typedef struct Unk4DB8 {
    u8 pad0[0x24];
    s32 posX;                           // 0x24 target posX (Player/RCCar posX)
    s32 posY;                           // 0x28 target posY (Player/RCCar posY)
    s32 posZ;                           // 0x2C target posZ (Player/RCCar posZ)
} Unk4DB8;

extern Monkey *D_800B4DC8_curMonkey;
extern Unk4DB8 *D_800B4DB8_monkeyTarget;
extern MonkeyNode *D_800B4DC0_monkeyNodes;
extern Game D_800EC410_game;
extern u32 D_800AEC40_monkeyClock;
extern s8 D_800AECE8_flyCircleSign[];
extern s8 D_800AECEC_flyOrbitDir[];
extern s16 D_800AECE0_monkeyFlyAttack[];
extern s16 D_800B8D60_flyMonkeyLastX;
extern s16 D_800B8D62_flyMonkeyLastZ;

extern void Monkey_SpawnSmoke_80039118(void);
extern u16 Monkey_Rand_80032E50(void);
extern s32 Monkey_NodeLink_8003388C(s16, s32);
extern void Monkey_PushNode_800350A0(s16);
extern void Monkey_FaceDest_80034854(void);
extern void Monkey_UpdateSpeed_8003B9E0(void);
extern void Monkey_SpawnSmokeBurst_80038FF8(void);
extern s32 Vec_Distance_800346A4(s32 *, s32 *);
extern void Sound_StopLoop_800881A8(s32, s32);
extern void Monkey_SelectNode_8003B094(s16, s16);
extern s32 Monkey_StageKind368OrRoom46_80033A0C(void);
extern s32 Monkey_InNodeAnim_80033C00(void);
extern void Monkey_PlanTurn_8003C224(void);
extern void Monkey_EndFly_80035E8C(void);
extern void Monkey_Explode_80036CA4(void);
extern s32 Monkey_ActionRunning_80033A5C(void);
extern s32 Vec_DistanceXZV_8003475C(s32 *, s32 *);
extern s32 rsin(s32);
extern s32 rcos(s32);
extern s32 Ground_GetHeight_80043420(s32, s32, s32);
extern void Monkey_UpdateToDest_800347F8(void);
extern void Monkey_TurnToTarget_8003CC5C(s32);
extern void Monkey_FlyAttack_8003CD44(s32);
extern s32 Monkey_PickFlyAttack_800374D8(void);
extern void Monkey_RestartAnim_800331D0(void);

void MonkeyAct_Fly_8003CDA4(void) {
    s32 m;
    s16 k;
    s16 r;
    u16 old;
    s32 a;
    s32 s;
    s32 sA;
    s32 sB;
    s32 sC;
    s32 c;
    s32 cc;
    s32 p;
    s16 h;
    s16 t;

    D_800B4DC8_curMonkey->flyTime++;
    D_800B4DC8_curMonkey->flags2 &= ~4;

    if (D_800B4DC8_curMonkey->flyTime < 30) {
        D_800B4DC8_curMonkey->flags.w |= 0x80000000;
        return;
    }

    D_800B4DC8_curMonkey->flags.w &= 0x7FFFFFFF;

    if (D_800B4DC8_curMonkey->hp < 1000) {
        Monkey_SpawnSmoke_80039118();
    }

    if (D_800B4DC8_curMonkey->hp <= 400) {
        if (!(D_800B4DC8_curMonkey->flags.b[3] & 1)) {
            D_800B4DC8_curMonkey->action = 30;
            D_800B4DC8_curMonkey->flags.w |= 0x1000000;
            D_800B4DC8_curMonkey->avoidNode = D_800B4DC8_curMonkey->nodeHistory[0];
            k = Monkey_Rand_80032E50() % D_800B4DC0_monkeyNodes[D_800B4DC8_curMonkey->nodeHistory[0]].openLinkCount;
            r = Monkey_NodeLink_8003388C(D_800B4DC8_curMonkey->nodeHistory[0], k);
            old = D_800B4DC8_curMonkey->nodeHistory[0];

            if (r == D_800B4DC8_curMonkey->nodeHistory[1]) {
                D_800B4DC8_curMonkey->nodeHistory[0] = Monkey_NodeLink_8003388C(D_800B4DC8_curMonkey->nodeHistory[0], (k + 1) % D_800B4DC0_monkeyNodes[D_800B4DC8_curMonkey->nodeHistory[0]].openLinkCount);
            } else {
                D_800B4DC8_curMonkey->nodeHistory[0] = r;
            }

            Monkey_PushNode_800350A0(r);
            D_800B4DC8_curMonkey->nodeHistory[1] = old;
        } else {
            Monkey_FaceDest_80034854();
            Monkey_UpdateSpeed_8003B9E0();
            Monkey_SpawnSmokeBurst_80038FF8();

            if (Vec_Distance_800346A4((s32 *)&D_800B4DC8_curMonkey->dest, &D_800B4DC8_curMonkey->posX) < D_800B4DC8_curMonkey->speed) {
                Sound_StopLoop_800881A8(0x6050, D_800B4DC8_curMonkey->loopSnd0);
                Monkey_SelectNode_8003B094(1, 1);

                if (Monkey_StageKind368OrRoom46_80033A0C() != 0) {
                    D_800B4DC8_curMonkey->collFlags = -0x4000;
                } else {
                    D_800B4DC8_curMonkey->collFlags = -0x8000;
                }

                if (D_800B4DC8_curMonkey->action != 9 && Monkey_InNodeAnim_80033C00() == 0) {
                    Monkey_PlanTurn_8003C224();
                }

                D_800B4DC8_curMonkey->hp = 1000;
                Monkey_EndFly_80035E8C();
                Monkey_Explode_80036CA4();
                return;
            }

            D_800B4DC8_curMonkey->posX += D_800B4DC8_curMonkey->vel.vx;
            D_800B4DC8_curMonkey->posY += D_800B4DC8_curMonkey->vel.vy;
            D_800B4DC8_curMonkey->posZ += D_800B4DC8_curMonkey->vel.vz;
        }
    } else {
        if (D_800B4DC8_curMonkey->action == 0x20) {
            Monkey_SpawnSmokeBurst_80038FF8();

            if (Monkey_ActionRunning_80033A5C() == 0) {
                D_800B4DC8_curMonkey->action = 30;
            }
        }

        if (D_800B4DC8_curMonkey->flyTime < 240) {
            D_800B4DC8_curMonkey->dest.vx = D_800B4DC8_curMonkey->posX;
            D_800B4DC8_curMonkey->dest.vy = D_800B4DC8_curMonkey->posY - 3000;
            D_800B4DC8_curMonkey->dest.vz = D_800B4DC8_curMonkey->posZ;
        } else {
            D_800B4DC8_curMonkey->destDist = Vec_DistanceXZV_8003475C(&D_800B4DC8_curMonkey->posX, (s32 *)&D_800B4DC8_curMonkey->dest);

            if (D_800EC410_game.frame % 300 == 0) {
                m = Monkey_Rand_80032E50() * Monkey_Rand_80032E50();
                if (m % 300 == 0) {
                    D_800AECE8_flyCircleSign[D_800B4DC8_curMonkey->nearSlot] = -D_800AECE8_flyCircleSign[D_800B4DC8_curMonkey->nearSlot];
                    if (D_800AECE8_flyCircleSign[D_800B4DC8_curMonkey->nearSlot] == -1) {
                        sA = D_800B4DC8_curMonkey->flyRadius * (rsin((D_800AEC40_monkeyClock * 5) & 0xFFF) + 0x1000) / 8192;
                        D_800B4DC8_curMonkey->dest.vx = D_800B4DC8_curMonkey->flyCenterX + sA * rsin((D_800AEC40_monkeyClock * 5) & 0xFFF) / 4096;
                        D_800B4DC8_curMonkey->dest.vy = D_800B4DB8_monkeyTarget->posY - 500;
                        D_800B4DC8_curMonkey->dest.vz = D_800B4DC8_curMonkey->flyCenterZ + sA * rcos((D_800AEC40_monkeyClock * 5) & 0xFFF) / 4096;
                    }
                }
            }

            if (D_800AECE8_flyCircleSign[D_800B4DC8_curMonkey->nearSlot] == 1) {
                if (D_800B4DC8_curMonkey->flyRadius > Vec_DistanceXZV_8003475C(&D_800B4DC8_curMonkey->flyCenterX, &D_800B4DB8_monkeyTarget->posX)) {
                    m = Monkey_Rand_80032E50() * Monkey_Rand_80032E50();
                    if (m % 600 == 0) {
                        D_800AECEC_flyOrbitDir[D_800B4DC8_curMonkey->nearSlot] = -D_800AECEC_flyOrbitDir[D_800B4DC8_curMonkey->nearSlot];
                    }

                    D_800B4DC8_curMonkey->dest.vx = D_800B4DB8_monkeyTarget->posX +
                        rsin(D_800AECEC_flyOrbitDir[D_800B4DC8_curMonkey->nearSlot] * D_800AEC40_monkeyClock * 30) * 1500 / 4096;
                    D_800B4DC8_curMonkey->dest.vy = MIN(D_800B4DB8_monkeyTarget->posY,
                        Ground_GetHeight_80043420(D_800B4DC8_curMonkey->dest.vx, D_800B4DC8_curMonkey->dest.vy, D_800B4DC8_curMonkey->dest.vz)) - 500;
                    D_800B4DC8_curMonkey->dest.vz = D_800B4DB8_monkeyTarget->posZ +
                        rcos(D_800AECEC_flyOrbitDir[D_800B4DC8_curMonkey->nearSlot] * D_800AEC40_monkeyClock * 30) * 1500 / 4096;
                } else {
                    sB = D_800B4DC8_curMonkey->flyRadius / 2 +
                        D_800B4DC8_curMonkey->flyRadius * (rsin(D_800AEC40_monkeyClock & 0xFFF) + 0x1000) / 16384;
                    D_800B4DC8_curMonkey->dest.vx = D_800B4DC8_curMonkey->flyCenterX + sB * rsin((D_800AEC40_monkeyClock * 30) & 0xFFE) / 4096;
                    D_800B4DC8_curMonkey->dest.vy = MIN(D_800B4DB8_monkeyTarget->posY,
                        Ground_GetHeight_80043420(D_800B4DC8_curMonkey->dest.vx, D_800B4DC8_curMonkey->dest.vy, D_800B4DC8_curMonkey->dest.vz)) - 300;
                    D_800B4DC8_curMonkey->dest.vz = D_800B4DC8_curMonkey->flyCenterZ + sB * rcos((D_800AEC40_monkeyClock * 30) & 0xFFE) / 4096;
                }
            } else {
                D_800B4DC8_curMonkey->flags2 |= 4;

                if (D_800B4DC8_curMonkey->destDist < 200) {
                    m = Monkey_Rand_80032E50() * Monkey_Rand_80032E50();
                    a = m % 4096;
                    cc = rsin(a);
                    h = D_800B4DC8_curMonkey->flyRadius;
                    sC = h / 2 + h * (cc % 4096 + 0x1000) / 16384;
                    D_800B4DC8_curMonkey->dest.vx = D_800B4DC8_curMonkey->flyCenterX + sC * rsin(a) / 4096;
                    D_800B4DC8_curMonkey->dest.vy = D_800B4DB8_monkeyTarget->posY - 500;
                    D_800B4DC8_curMonkey->dest.vz = D_800B4DC8_curMonkey->flyCenterZ + sC * rcos(a) / 4096;
                }
            }
        }

        Monkey_UpdateToDest_800347F8();
        Monkey_UpdateSpeed_8003B9E0();

        if (D_800B4DC8_curMonkey->destDist > 100) {
            D_800B4DC8_curMonkey->posX += D_800B4DC8_curMonkey->vel.vx;
            D_800B4DC8_curMonkey->posZ += D_800B4DC8_curMonkey->vel.vz;
        }

        if (D_800B4DC8_curMonkey->flyTime < 240) {
            D_800B4DC8_curMonkey->posY -= 5;
        } else {
            s = rcos(D_800AEC40_monkeyClock * 4096 / 80);
            c = rcos(D_800AEC40_monkeyClock * 4096 / 40);
            p = rcos((D_800AEC40_monkeyClock - 1) * 4096 / 40);
            D_800B4DC8_curMonkey->posY += D_800B4DC8_curMonkey->vel.vy + (s * 30 / 4096 + 60) * (c - p) / 4096;
        }

        D_800B4DC8_curMonkey->posY = MIN(D_800B4DC8_curMonkey->posY,
            Ground_GetHeight_80043420(D_800B4DC8_curMonkey->posX, D_800B4DC8_curMonkey->posY, D_800B4DC8_curMonkey->posZ));

        if (D_800B4DC8_curMonkey->flyTime < 240) {
            Monkey_TurnToTarget_8003CC5C(0x71);
        }

        if (D_800B4DC8_curMonkey->shotsLeft > 0 && D_800AECE0_monkeyFlyAttack[D_800B4DC8_curMonkey->id] != 100) {
            Monkey_FlyAttack_8003CD44(D_800AECE0_monkeyFlyAttack[D_800B4DC8_curMonkey->id]);
        }

        if (Monkey_ActionRunning_80033A5C() == 0) {
            if (((D_800B4DC8_curMonkey->flags.w >> 23) & 1) && (t = Monkey_PickFlyAttack_800374D8()) != 100) {
                D_800AECE0_monkeyFlyAttack[D_800B4DC8_curMonkey->id] = t;
                Monkey_FlyAttack_8003CD44(t);
            } else {
                Monkey_RestartAnim_800331D0();
            }
        }
    }

    D_800B8D60_flyMonkeyLastX = D_800B4DC8_curMonkey->posX; // LastX/LastZ are written, never read
    D_800B8D62_flyMonkeyLastZ = D_800B4DC8_curMonkey->posZ;
}
