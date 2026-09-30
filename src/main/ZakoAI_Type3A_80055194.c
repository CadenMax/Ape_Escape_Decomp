#include "ctx.h"
#include "game.h"
#include "zako.h"

typedef struct Vec8 {
    s16 vx, vy, vz, pad;
} Vec8;

extern Game D_800EC410_game;
/* two overlay entry points that share one load address (level 0x51 / 0x52) */
extern void D_8013D6B8(s32, s32, s32);
extern void D_8013D6B8_lvl52(s32, s32, s32);
extern void D_80141418(s32, s32, s32);

extern void Zako_WarpToPathPoint_80058658(Zako *, s32);
extern void Zako_FacePathPoint_8005868C(Zako *, s32);
extern void Zako_Defeat_80051F3C(Zako *);
extern void func_800A3820(void *, s32, s32);
extern void Items_Drop_80083B78(s32, void *, s32, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);

void ZakoAI_Type3A_80055194(Zako *o) {
    Vec8 sp10;
    Vec8 sp18;
    void (*fn)(s32, s32, s32);

    if (!((o->flags.w >> 3) & 1)) {
        if (o->type == 0x43) {
            o->hitAnim = 1;
            o->shadowSize = 100;
            o->viewRadius = 0x104;
            o->flags.w &= ~0x1000;
            o->radius = 100;
        } else {
            o->shadowSize = 0;
            o->flags.w = (o->flags.w & ~0x1000) | 0x200;
        }
        if (o->pathLen != 0) {
            Zako_WarpToPathPoint_80058658(o, 0);
            Zako_FacePathPoint_8005868C(o, 1);
        }
        o->anim = 0;
        o->animFrame = *o->animTable;
        o->flags.w |= 8;
    }
    if ((o->contact >> 28) == 0xB) {
        if (D_800EC410_game.room == 0x51) {
            fn = D_8013D6B8;
        } else if (D_800EC410_game.room == 0x52) {
            fn = D_8013D6B8_lvl52;
        } else {
            fn = D_80141418;
        }
        fn((s16)o->posX, (s16)o->posY, (s16)o->posZ);
        Zako_Defeat_80051F3C(o);
        func_800A3820(&sp18, 0, 8);
        sp18.vx = o->posX;
        sp18.vy = o->posY - 0x40;
        sp18.vz = o->posZ;
        sp10 = sp18;
        Items_Drop_80083B78(2, &sp10, 2, 0);
        Obj_PlaySE_80055424(o, 0x69);
        Obj_PlaySE_80055424(o, 0x7A);
    }
}
