#include "ctx.h"
#include "zako.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Vec4s;

extern void *func_800A3820(void *dst, s32 val, s32 len);
extern void Effect_BigBurst_8006B37C(Vec4s *v);

void ZakoAI_Type19_StartColumnFX_8013ECE4(Zako *arg0) {
    Vec4s sp10;
    Vec4s sp18;

    func_800A3820(&sp18, 0, 8);
    sp18.unk0 = arg0->posX;
    sp18.unk2 = arg0->posY;
    sp18.unk4 = arg0->posZ;
    sp10 = sp18;
    Effect_BigBurst_8006B37C(&sp10);
}
