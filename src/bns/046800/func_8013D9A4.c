#include "ctx.h"
#include "zako.h"
#include "game.h"

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

extern Game D_800EC410;
extern u8 D_800B1E04;

extern s32 Room_AreaAt_80079858(s32, s32, s32);
extern s16 Zako_GetGroundY_80056C78(Zako *, s32, s32, s32);
extern void func_800702E4(Vec3s *, u8 *, s32, s32, s32);

void func_8013D9A4(Zako *actor, s32 arg1, s32 arg2) {
    Vec3s sp18;
    s32 temp;
    s32 val;
    s32 res;
    s32 lim;
    u32 m;

    temp = arg2 + arg1;
    if ((u32) (Room_AreaAt_80079858(actor->posX, temp, actor->posZ) & 0xFFFF) >> 12 == 1) {
        val = actor->velY + arg1;
        if (val < 0) {
            val = -val;
        }
        if (val < 0x300) {
            res = Zako_GetGroundY_80056C78(actor, 0, 0, 0) - 0x96;
            lim = temp + 0x12C;
            if (res < lim) {
                actor->posY = res;
                return;
            }
            actor->posY = lim;
            actor->velY = actor->velY + arg1;
        }
    } else {
        m = D_800EC410.frame;
        m = m % 30;
        if (m == 0 || m == 5) {
            sp18.x = actor->posX;
            sp18.y = -0x8E4;
            sp18.z = actor->posZ;
            func_800702E4(&sp18, &D_800B1E04, 1, 0, 0);
        }
    }
}
