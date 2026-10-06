#include "ctx.h"
#include "monkey.h"

typedef struct Target {
    u8 pad0[0x24];
    u16 posX;                           // 0x24 target posX (low 16 bits of Player/RCCar posX)
    u16 unk26;
    u16 posY;                           // 0x28 target posY (low 16 bits of Player/RCCar posY)
    u16 unk2A;
    u16 posZ;                           // 0x2C target posZ (low 16 bits of Player/RCCar posZ)
    u8 pad2E[0x5C - 0x2E];
    u16 unk5C;
    u8 pad5E[2];
    SVECTOR unk60;
    u8 pad68[0x78 - 0x68];
    u8 unk78;
    u8 pad79[0x7E - 0x79];
    u16 unk7E;
    u8 pad80[0x96 - 0x80];
    u16 unk96;
    u8 pad98[0x16C - 0x98];
    u16 *unk16C;
    u8 pad170[0x222 - 0x170];
    u8 unk222;
} Target;

extern Monkey *D_800B4DC8_curMonkey;
extern Target *D_800B4DB8_monkeyTarget;
extern u32 D_800AEC40_monkeyClock;

extern s32 func_8002FC40(s32);
extern s32 func_8002FB70(s32);
extern void func_80030200(SVECTOR *, SVECTOR *);
extern s32 Monkey_AnimId_80032EA4(void);
extern s32 Monkey_QueueVoice_80033764(s32 a, s32 b);
extern s32 Weapon_Spawn_80059324(SVECTOR *a, Monkey *b, s32 c, SVECTOR *d);

void Monkey_FireGun_80033E6C(s16 kind) {
    SVECTOR pos;
    SVECTOR vel;
    s32 vx, vy, vz;
    s32 k;
    s32 j;
    s32 px, py, pz;
    s32 a;
    s32 n;
    s32 y;
    s16 t;
    Monkey *p;

    vel.vx = D_800B4DB8_monkeyTarget->posX + func_8002FC40((D_800AEC40_monkeyClock << 12) / 100) * 400 / 4096 - D_800B4DC8_curMonkey->posX;
    vel.vz = D_800B4DB8_monkeyTarget->posZ + func_8002FB70((D_800AEC40_monkeyClock << 12) / 100) * 400 / 4096 - D_800B4DC8_curMonkey->posZ;
    if (kind == 0) {
        vel.vy = D_800B4DB8_monkeyTarget->posY + 0x7D - D_800B4DC8_curMonkey->posY;
    } else {
        vel.vy = D_800B4DB8_monkeyTarget->posY - D_800B4DC8_curMonkey->posY;
    }
    func_80030200(&vel, &vel);
    // do/while(0) here and below: they steer register allocation (vx/vy in t1/t0); needed for the byte match
    do {
        vel.vx = vx = vel.vx / 64;
        vel.vy = vy = vel.vy / 64;
        vel.vz = vz = vel.vz / 64;
        pos.vx = px = (u16)D_800B4DC8_curMonkey->posX;
        pos.vy = py = (u16)D_800B4DC8_curMonkey->posY;
        pos.vz = pz = (u16)D_800B4DC8_curMonkey->posZ;
    } while (0);
    if (D_800B4DC8_curMonkey->action == 0x1E) {
        pos.vy = py + 0x14;
    } else {
        pos.vx = px + vx * 3;
        do {
            t = py - 100;
            pos.vy = t + vy * 2;
        } while (0);
        pos.vz = pz + vz * 3;
    }
    y = vel.vy;
    n = ((y << 6) >= 0) ? (y << 6) : -(y << 6);
    if (D_800B4DC8_curMonkey->action != 0x1E) {
        if ((s16)n < 0x424) {
            k = 4;
        } else if ((s16)n < 0xB50) {
            k = (y > 0) ? 2 : 6;
        } else {
            k = (y > 0) ? 0 : 8;
        }
            D_800B4DC8_curMonkey->animFrame = D_800B4DC8_curMonkey->animStart = ((u16 *)D_800B4DC8_curMonkey->animTable)[Monkey_AnimId_80032EA4() * 4] + k;
        D_800B4DC8_curMonkey->dir.vx = vel.vx;
        D_800B4DC8_curMonkey->dir.vz = vel.vz;
        func_80030200(&D_800B4DC8_curMonkey->dir, &D_800B4DC8_curMonkey->dir);
    }
    if ((kind == 0 && (D_800AEC40_monkeyClock & 3) == 0) || (kind == 5 && D_800AEC40_monkeyClock % 5 == 0)) {
        D_800B4DC8_curMonkey->actionTime++;
        if (kind == 5) {
            j = 2;
            vel.vx = vel.vx * 180 / 100;
            vel.vy = vel.vy * 180 / 100;
            vel.vz = vel.vz * 180 / 100;
            Monkey_QueueVoice_80033764(0x4F, 3);
        } else {
            j = 1;
            vel.vx <<= j;
            vel.vy <<= j;
            vel.vz <<= j;
            Monkey_QueueVoice_80033764(100, j);
            Monkey_QueueVoice_80033764(100, 3);
        }
        Weapon_Spawn_80059324(&pos, D_800B4DC8_curMonkey, j, &vel);
        D_800B4DC8_curMonkey->animFrame = D_800B4DC8_curMonkey->animStart + 1;
        D_800B4DC8_curMonkey->shotsLeft--;
    }
}
