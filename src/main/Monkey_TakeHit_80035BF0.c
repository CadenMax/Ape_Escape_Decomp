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
    s32 unk24;
    s32 unk28;
    s32 unk2C;
} UnkPlayer;

extern UnkPlayer *D_800B4DB8_monkeyTarget;
extern Monkey *D_800B4DC8_curMonkey;

extern s32 Monkey_QueueVoice_80033764(s32 a, s32 b);
extern s32 Monkey_SetAction_80033240(s32 a);
extern void Sound_PlaySEAt_80087AF8(s32, Vec16_3 *);
extern void Effect_Hit_8006B42C(Vec16 *arg0);
extern s32 Monkey_IsJumping_80033C54(void);

void Monkey_TakeHit_80035BF0(s16 arg0) {
    Vec16_3 sp10;
    Vec16 sp18;

    if (Monkey_IsJumping_80033C54() == 0) {
        D_800B4DC8_curMonkey->dest.vx = D_800B4DB8_monkeyTarget->unk24;
        D_800B4DC8_curMonkey->dest.vy = D_800B4DB8_monkeyTarget->unk28;
        D_800B4DC8_curMonkey->dest.vz = D_800B4DB8_monkeyTarget->unk2C;
    }
    Monkey_SetAction_80033240(arg0);
    if (arg0 == 0x30) {
        D_800B4DC8_curMonkey->hitCooldown = 0x5A;
    } else {
        D_800B4DC8_curMonkey->hitCooldown = 0x1E;
    }
    D_800B4DC8_curMonkey->unk124 = 0x78;
    D_800B4DC8_curMonkey->contact = 0;
    Monkey_QueueVoice_80033764(0x47, 3);
    if (((D_800B4DC8_curMonkey->flags.w >> 21) & 1) == 0) {
        sp10.x = D_800B4DC8_curMonkey->posX;
        sp10.y = D_800B4DC8_curMonkey->posY;
        sp10.z = D_800B4DC8_curMonkey->posZ;
        Sound_PlaySEAt_80087AF8(0x4E, &sp10);
        D_800B4DC8_curMonkey->unk158 = 0x32;
        D_800B4DC8_curMonkey->flags.w |= 0x200000;
    }
    sp18.x = D_800B4DC8_curMonkey->posX;
    sp18.y = D_800B4DC8_curMonkey->posY - 0x80;
    sp18.z = D_800B4DC8_curMonkey->posZ;
    Effect_Hit_8006B42C(&sp18);
}
