#include "ctx.h"
#include "zako.h"

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} Vec8;

extern void *func_800A3820(void *dst, s32 val, s32 len);
extern void func_8005740C(Vec8 *arg0);
extern void Effect_Spawn_80069918(s32 arg0, void *arg1);

// spawns effect 0x117 plus func_8005740C at pos + offset; func_80053C34 (deflected hit) + 5 BNS
void func_8005746C(Zako *arg0, s32 arg1, s32 arg2, s32 arg3) {
    Vec8 sp10;
    Vec8 sp18;

    func_800A3820(&sp18, 0, 8);
    sp18.vx = (u16)arg0->posX + arg1;
    sp18.vy = (u16)arg0->posY - arg2;
    sp18.vz = (u16)arg0->posZ + arg3;
    sp10 = sp18;
    func_8005740C(&sp10);
    Effect_Spawn_80069918(0x117, &sp10);
}
