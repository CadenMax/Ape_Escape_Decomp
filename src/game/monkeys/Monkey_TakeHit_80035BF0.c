#include "ctx.h"
#include "monkey.h"

typedef struct {
    u16 x, y, z;
} Vec16_3;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Vec16;

typedef struct {
    char unk0[0x24];
    s32 posX;                           // 0x24 target posX (Player/RCCar posX)
    s32 posY;                           // 0x28 target posY (Player/RCCar posY)
    s32 posZ;                           // 0x2C target posZ (Player/RCCar posZ)
} UnkPlayer;

extern UnkPlayer *D_800B4DB8_monkeyTarget;
extern Monkey *D_800B4DC8_curMonkey;

extern s32 Monkey_QueueVoice_80033764(s32 a, s32 b);
extern s32 Monkey_SetAction_80033240(s32 a);
extern void Sound_PlaySEAt_80087AF8(s32, Vec16_3 *);
extern void Effect_Hit_8006B42C(Vec16 *arg0);
extern s32 Monkey_IsJumping_80033C54(void);

void Monkey_TakeHit_80035BF0(s16 act) {
    Vec16_3 pos;
    Vec16 hitPos;

    if (Monkey_IsJumping_80033C54() == 0) {
        D_800B4DC8_curMonkey->dest.vx = D_800B4DB8_monkeyTarget->posX;
        D_800B4DC8_curMonkey->dest.vy = D_800B4DB8_monkeyTarget->posY;
        D_800B4DC8_curMonkey->dest.vz = D_800B4DB8_monkeyTarget->posZ;
    }

    Monkey_SetAction_80033240(act);

    if (act == 0x30) {
        D_800B4DC8_curMonkey->hitCooldown = 0x5A;
    } else {
        D_800B4DC8_curMonkey->hitCooldown = 0x1E;
    }

    D_800B4DC8_curMonkey->bodyHitCooldown = 0x78;
    D_800B4DC8_curMonkey->contact = 0;
    Monkey_QueueVoice_80033764(0x47, 3);

    if (((D_800B4DC8_curMonkey->flags.w >> 21) & 1) == 0) {
        pos.x = D_800B4DC8_curMonkey->posX;
        pos.y = D_800B4DC8_curMonkey->posY;
        pos.z = D_800B4DC8_curMonkey->posZ;
        Sound_PlaySEAt_80087AF8(0x4E, &pos);
        D_800B4DC8_curMonkey->unk158 = 0x32;
        D_800B4DC8_curMonkey->flags.w |= 0x200000;
    }

    hitPos.x = D_800B4DC8_curMonkey->posX;
    hitPos.y = D_800B4DC8_curMonkey->posY - 0x80;
    hitPos.z = D_800B4DC8_curMonkey->posZ;
    Effect_Hit_8006B42C(&hitPos);
}
