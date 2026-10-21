#include "ctx.h"
#include "zako.h"

typedef struct Entry {
    u16 start;                          // first frame of the animation
    u16 unk2;
} Entry;

typedef struct Obj {
    char pad0[0x24];
    s16 unk24;
} Obj;

typedef struct Part {
    char pad0[8];
    s16 bone;                           // attach point bone
    s16 vertex;                         // attach point vertex
} Part;

extern void Obj_Countdown_800558AC(Zako *, s32);
extern Obj *Collision_GetShape_800721D0(s32);
extern s32 Collision_GetType_80072214(s32);
extern void Zako_TakeHit_80052600(Zako *);
extern void Zako_PlayHitEffect_80052884(Zako *);
extern void ZakoAI_Type6B_StopLoopSE_8013F1B0();
extern s32 Player_WithinXZ_80057114(s32, s32, s32);
extern void ZakoAI_Type6B_Remove_8013F800(Zako *);
extern void ZakoAI_Type6B_SetAnim_8013F1F4(Zako *, s32);
extern void ZakoAI_Type6B_StartLoopSE_8013F170(Zako *, s32);

s32 ZakoAI_Type6B_CheckHit_8013F8BC(Zako *z) {
    u32 flags;
    Obj *obj;
    s32 kind;

    if (z->kbMode != 0) {
        ZakoAI_Type6B_StopLoopSE_8013F1B0();

        if (z->life != 0) {
            if (Player_WithinXZ_80057114(z->posX, z->posZ, 1000) != 0) {
                Part *a = (Part *)z->attach0;
                Part *b = (Part *)z->attach1;
                b->bone = 0x10;
                a->bone = 0x10;
                a->vertex = 0xCB;
                b->vertex = 0xC5;
                z->prevAnim = 5;
            } else {
                z->prevAnim = 8;
            }
        } else {
            z->prevAnim = 9;
        }

        if (z->homeY + 0x600 < z->posY) {
            ZakoAI_Type6B_Remove_8013F800(z);
        }

        return 1;
    }

    flags = z->flags.w;
    if ((flags >> 20) & 1) {
        z->flags.w = flags & 0xFFEFFFFF;

        if (z->life != 0) {
            if (Player_WithinXZ_80057114(z->posX, z->posZ, 1000) != 0) {
                z->state = 0xA;
                ZakoAI_Type6B_SetAnim_8013F1F4(z, 5);
                ZakoAI_Type6B_StartLoopSE_8013F170(z, 0x65);
                return 0;
            }

            z->state = 9;
            ZakoAI_Type6B_SetAnim_8013F1F4(z, 8);
            z->unkDD = 0;
        } else {
            z->state = 0xC;
            z->anim = 9;
            z->animFrame = ((Entry *)z->animTable)[9].start;
            Obj_Countdown_800558AC(z, 0x1E);
            z->unkDD = 0;
        }
    } else if (z->unkDD != 0) {
        if ((z->contact >> 28) == 0xB) {
            obj = Collision_GetShape_800721D0((u16) z->contact & 0xFFF);
            kind = Collision_GetType_80072214((u16) z->contact & 0xFFF);
            if (((obj->unk24 & 0xFF00) != 0xD00) && (kind != 2)) {
                z->prevAnim = z->anim;
                z->anim = z->hitAnim;
                z->animFrame = ((Entry *)z->animTable)[z->anim].start;
                Zako_TakeHit_80052600(z);
                Zako_PlayHitEffect_80052884(z);
                return 1;
            }
        }
    }

    return 0;
}
