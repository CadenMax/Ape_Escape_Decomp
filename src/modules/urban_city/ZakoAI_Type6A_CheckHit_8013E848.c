#include "ctx.h"
#include "zako.h"

typedef struct Entry {
    u16 start;                          // first frame
    u16 end;                            // last frame
} Entry;

typedef struct Obj {
    char pad0[0x24];
    s16 unk24;
} Obj;

extern void Obj_Countdown_800558AC(Zako *, s32);
extern void ZakoAI_Type6A_StartSwing_8013E804(Zako *);
extern Obj *Collision_GetShape_800721D0(s32);
extern s32 Collision_GetType_80072214(s32);
extern void Zako_TakeHit_80052600(Zako *);
extern void Zako_PlayHitEffect_80052884(Zako *);

s32 ZakoAI_Type6A_CheckHit_8013E848(Zako *z) {
    u32 flags;
    Obj *obj;
    s32 kind;

    flags = z->flags.w;
    if ((flags >> 20) & 1) {
        z->flags.w = flags & 0xFFEFFFFF;

        if (z->life == 0) {
            z->state = 0xC;
            z->anim = 4;
            z->animFrame = ((Entry *)z->animTable)[4].start;
            Obj_Countdown_800558AC(z, 0x1E);
            return 0;
        }

        ZakoAI_Type6A_StartSwing_8013E804(z);
        return 0;
    }

    if (z->unkDD != 0) {
        if ((z->contact >> 28) == 0xB) {
            obj = Collision_GetShape_800721D0((u16) z->contact & 0xFFF);
            kind = Collision_GetType_80072214((u16) z->contact & 0xFFF);
            if (((obj->unk24 & 0xFF00) != 0xD00) && (kind != 2)) {
                z->prevAnim = z->anim;
                z->anim = z->hitAnim;
                z->animFrame = ((Entry *)z->animTable)[z->anim].start;
                Zako_TakeHit_80052600(z);
                Zako_PlayHitEffect_80052884(z);
                z->unkDD = 0;
                return 1;
            }

            return 0;
        }

        return 0;
    }

    return 0;
}
