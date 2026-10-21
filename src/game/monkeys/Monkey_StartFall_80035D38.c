#include "ctx.h"
#include "monkey.h"

typedef struct {
    u16 x, y, z;
} Vec16_3;

extern Monkey *D_800B4DC8_curMonkey;

extern s32 Monkey_SetAction_80033240(s32 a);
extern s32 Monkey_QueueVoice_80033764(s32 a, s32 b);
extern void Sound_PlaySEAt_80087AF8(s32, Vec16_3 *);

void Monkey_StartFall_80035D38(void) {
    Vec16_3 pos;
    Monkey *m;

    m = D_800B4DC8_curMonkey;
    Monkey_SetAction_80033240(0x2F);
    m->hitCooldown = 0x1E;
    m->actionTimer = 0;
    m->bodyHitCooldown = 0x78;
    m->hopBaseY = m->posY + 0x80;
    Monkey_QueueVoice_80033764(0x47, 3);

    if (!((m->flags.w >> 0x15) & 1)) {
        pos.x = D_800B4DC8_curMonkey->posX;
        pos.y = D_800B4DC8_curMonkey->posY;
        pos.z = D_800B4DC8_curMonkey->posZ;
        Sound_PlaySEAt_80087AF8(0x4E, &pos);
        m->unk158 = 0x32;
        m->flags.w |= 0x200000;
    }
}
