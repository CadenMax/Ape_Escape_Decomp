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
    Vec16_3 sp10;
    Monkey *p;

    p = D_800B4DC8_curMonkey;
    Monkey_SetAction_80033240(0x2F);
    p->hitCooldown = 0x1E;
    p->unk92 = 0;
    p->unk124 = 0x78;
    p->hopBaseY = p->posY + 0x80;
    Monkey_QueueVoice_80033764(0x47, 3);
    if (!((p->flags.w >> 0x15) & 1)) {
        sp10.x = D_800B4DC8_curMonkey->posX;
        sp10.y = D_800B4DC8_curMonkey->posY;
        sp10.z = D_800B4DC8_curMonkey->posZ;
        Sound_PlaySEAt_80087AF8(0x4E, &sp10);
        p->unk158 = 0x32;
        p->flags.w |= 0x200000;
    }
}
