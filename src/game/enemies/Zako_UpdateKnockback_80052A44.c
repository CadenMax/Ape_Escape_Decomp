#include "ctx.h"
#include "zako.h"

typedef struct {
    s16 start;                          // first frame of the animation
    u16 end;                            // last frame of the animation
} Anim;

typedef struct {
    u8 pad0[2];
    s8 gravity;                         // added to velY every frame of the airborne knockback (debug kbMode 1 adds zakoCtl value3 instead)
    u8 pad3;
} Struct800AF410;

extern ZakoCtl D_800E7890_zakoCtl;
extern Struct800AF410 D_800AF410_knockbackTable[];

extern void Zako_CheckHit_800529C0(void);
extern s16 Zako_MoveGetGround_800527AC(Zako *);
extern void Zako_HoldAnimEnd_80052678(Zako *);
extern s32 Zako_KnockbackBounce_800526A8(Zako *, s16);
extern s32 Zako_KnockbackSlide_80052820(Zako *);

#define ABSDIFF(a, b) (((a) - (b)) < 0 ? ((b) - (a)) : ((a) - (b)))

u16 Zako_UpdateKnockback_80052A44(Zako *obj) {
    s16 ground;
    u16 r;
    s32 v;
    s32 t;

    if (obj->kbMode == 0) {
        Zako_CheckHit_800529C0();
        return 0;
    }

    obj->kbFrames++;

    if (!((obj->flags.w >> 20) & 1)) {
        ground = Zako_MoveGetGround_800527AC(obj);
        Zako_HoldAnimEnd_80052678(obj);

        switch (obj->kbMode) {
        case 4:
            if (Zako_KnockbackBounce_800526A8(obj, ground) != 0)
                obj->flags.w |= 0x100000;
            v = obj->velY;

            if (D_800E7890_zakoCtl.kbMode == 1)
                t = v + D_800E7890_zakoCtl.value3;
            else
                t = v + D_800AF410_knockbackTable[obj->kbIndex].gravity;
            obj->velY = t;
            break;
        case 5:
            if (Zako_KnockbackSlide_80052820(obj) != 0 || ABSDIFF(obj->posY, ground) > 0x80)
                obj->flags.w |= 0x100000;
            obj->posY = ground;
            break;
        }

        return 1;
    } else {
        if (obj->animFrame == ((Anim *)obj->animTable)[obj->anim].end)
            return 2;
    }
}
