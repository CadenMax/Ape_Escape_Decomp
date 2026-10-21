#include "ctx.h"
#include "monkey.h"

extern Monkey *D_800B4DC8_curMonkey;
extern MonParams *D_800B4DB0_monParams;
extern s32 D_800AEC40_monkeyClock;

extern s32 Monkey_IsJumping_80033C54(void);
extern void *memset(void *, s32, s32);
extern void Effect_SpawnStreak_8006E13C(SVECTOR *, SVECTOR *, s32);
extern s32 Monkey_StageKind368OrRoom46_80033A0C(void);
extern s32 rsin(s32);
extern s32 rcos(s32);
extern s32 Monkey_IsSwimming_80033C20(void);

void Monkey_UpdateSpeed_8003B9E0(void) {
    SVECTOR b;
    SVECTOR a;
    SVECTOR w;
    Monkey *m1, *m2, *m3, *m4, *m5;
    s32 spd;
    s32 d;
    s32 n1;
    s32 n2;
    s32 n3;
    s16 t16;
    s32 ang;
    s32 nn;
    s32 y;
    s32 x;
    s32 s;

    if (Monkey_IsJumping_80033C54() != 0) {
        D_800B4DC8_curMonkey->speed = 0x32;
        return;
    }

    m1 = D_800B4DC8_curMonkey;
    if (m1->flags2 & 1) {
        m1->actionTime++;
        n1 = m1->actionLen;
        if (m1->actionTime >= n1) {
            spd = D_800B4DB0_monParams[m1->id].speed2;
            m1->actionLen = 0;
            m1->actionTime = 0;
            m1->flags2 &= ~1;
        } else {
            d = n1 - m1->actionTime;
            d = d * d;
            nn = n1 * n1;
            spd = D_800B4DB0_monParams[m1->id].speed2 + D_800B4DB0_monParams[m1->id].speed2 * (d << 2) / nn;
        }

        memset(&a, 0, 8);
        a.vx = D_800B4DC8_curMonkey->posX;
        a.vy = D_800B4DC8_curMonkey->posY;
        a.vz = D_800B4DC8_curMonkey->posZ;
        b = a;
        memset(&w, 0, 8);
        w.vx = -D_800B4DC8_curMonkey->dir.vx / 16;
        w.vz = -D_800B4DC8_curMonkey->dir.vz / 16;
        a = w;
        Effect_SpawnStreak_8006E13C(&b, &a, 0);
    } else if (m1->action == 0x3D) {
        spd = D_800B4DB0_monParams[m1->id].speed2 * 6;
        x = D_800B4DB0_monParams[m1->id].speed2 * 2 + m1->actionTime * 3;
        if (x < spd) {
            spd = x;
        }
    } else if (m1->action == 0x3E) {
        n2 = m1->actionTime - 10;
        spd = (m1->actionLen - n2) * D_800B4DB0_monParams[m1->id].speed2 / m1->actionLen;
    } else {
        if (Monkey_StageKind368OrRoom46_80033A0C() != 0) {
            spd = D_800B4DB0_monParams[D_800B4DC8_curMonkey->id].speed2;
        } else {
            m2 = D_800B4DC8_curMonkey;
            if (m2->action == 0x1E) {
                spd = 0x168;

                if (!((m2->flags2 >> 2) & 1)) {
                    if (m2->flags.b[3] & 1) {
                        spd = D_800B4DB0_monParams[m2->id].speed2 * 120 / 100;
                    } else if (m2->flyTime < 0xB4) {
                        t16 = D_800B4DB0_monParams[m2->id].speed2;
                        y = t16;
                        spd = y / 10;
                    } else {
                        spd = rsin(D_800AEC40_monkeyClock * 6) * 50 / 4096 + 0xF0;
                    }
                }
            } else if (m2->action == 0x20) {
                spd = rsin(D_800AEC40_monkeyClock * 6) * 50 / 4096 + 0xF0;
            } else if (m2->action == 0x1A || m2->action == 0x35) {
                if (Monkey_StageKind368OrRoom46_80033A0C() != 0) {
                    spd = D_800B4DB0_monParams[D_800B4DC8_curMonkey->id].speed2 * 2;
                } else {
                    spd = D_800B4DB0_monParams[D_800B4DC8_curMonkey->id].speed1 * 80 / 100;
                }
            } else if (m2->alerted == 1) {
                n3 = m2->targetDist;
                if (n3 >= 0x259) {
                    n3 = 0x258;
                }

                ang = (n3 << 12) / 2400;
                s = rcos(ang) < 0 ? 0 : rcos(ang);
                t16 = D_800B4DB0_monParams[D_800B4DC8_curMonkey->id].speed2;
                spd = t16 + t16 / 2 * s / 4096;
            } else {
                spd = 0;

                if (m2->alerted == 0) {
                    spd = D_800B4DB0_monParams[m2->id].speed1;
                }
            }
        }

        if (Monkey_IsSwimming_80033C20() != 0) {
            spd = D_800B4DB0_monParams[D_800B4DC8_curMonkey->id].speed1 * 2;
        } else if (D_800B4DC8_curMonkey->action == 9) {
            t16 = D_800B4DB0_monParams[D_800B4DC8_curMonkey->id].speed2;
            spd = t16 / 2;
        }

        m3 = D_800B4DC8_curMonkey;
        if (m3->turnLeft > 0) {
            spd = spd * 40 / 100;
        } else if (m3->turnSteps > 0) {
            if (m3->alerted == 1) {
                spd = spd * 85 / 100;
            } else {
                spd = spd / 5;
            }
        }
    }

    D_800B4DC8_curMonkey->vel = D_800B4DC8_curMonkey->toDest;
    m4 = D_800B4DC8_curMonkey;
    if (m4->action == 9) {
        m4->vel.vz = 0;
        m4->vel.vx = 0;
    }

    m5 = D_800B4DC8_curMonkey;
    m5->vel.vx = m5->vel.vx * spd / 32768;
    m5->vel.vy = m5->vel.vy * spd / 32768;
    m5->vel.vz = m5->vel.vz * spd / 32768;

    if (m5->action == 3 || m5->action == 8 || m5->action == 0xC || m5->action == 0x24) {
        D_800B4DC8_curMonkey->speed = spd * 74 / 100;
    } else {
        m5->speed = spd;
    }
}
