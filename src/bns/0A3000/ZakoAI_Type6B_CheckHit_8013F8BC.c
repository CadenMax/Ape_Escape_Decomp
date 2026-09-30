#include "ctx.h"
#include "zako.h"

typedef struct Entry {
    u16 unk0;
    u16 unk2;
} Entry;

typedef struct Obj {
    char pad0[0x24];
    s16 unk24;
} Obj;

typedef struct Part {
    char pad0[8];
    s16 unk8;
    s16 unkA;
} Part;

extern void Obj_Countdown_800558AC(Zako *, s32);
extern Obj *Collision_GetShape_800721D0(s32);
extern s32 Collision_GetType_80072214(s32);
extern void Zako_TakeHit_80052600(Zako *);
extern void Zako_PlayHitFX_80052884(Zako *);
extern void ZakoAI_Type6B_StopLoopSE_8013F1B0();
extern s32 Player_WithinXZ_80057114(s32, s32, s32);
extern void ZakoAI_Type6B_Remove_8013F800(Zako *);
extern void ZakoAI_Type6B_SetAnim_8013F1F4(Zako *, s32);
extern void ZakoAI_Type6B_StartLoopSE_8013F170(Zako *, s32);

s32 ZakoAI_Type6B_CheckHit_8013F8BC(Zako *arg0) {
    u32 temp;
    Obj *obj;
    s32 kind;

    if (arg0->kbMode != 0) {
        ZakoAI_Type6B_StopLoopSE_8013F1B0();
        if (arg0->life != 0) {
            if (Player_WithinXZ_80057114(arg0->posX, arg0->posZ, 1000) != 0) {
                Part *a = (Part *)arg0->attach0;
                Part *b = (Part *)arg0->attach1;
                b->unk8 = 0x10;
                a->unk8 = 0x10;
                a->unkA = 0xCB;
                b->unkA = 0xC5;
                arg0->prevAnim = 5;
            } else {
                arg0->prevAnim = 8;
            }
        } else {
            arg0->prevAnim = 9;
        }
        if (arg0->homeY + 0x600 < arg0->posY) {
            ZakoAI_Type6B_Remove_8013F800(arg0);
        }
        return 1;
    }
    temp = arg0->flags.w;
    if ((temp >> 20) & 1) {
        arg0->flags.w = temp & 0xFFEFFFFF;
        if (arg0->life != 0) {
            if (Player_WithinXZ_80057114(arg0->posX, arg0->posZ, 1000) != 0) {
                arg0->state = 0xA;
                ZakoAI_Type6B_SetAnim_8013F1F4(arg0, 5);
                ZakoAI_Type6B_StartLoopSE_8013F170(arg0, 0x65);
                return 0;
            }
            arg0->state = 9;
            ZakoAI_Type6B_SetAnim_8013F1F4(arg0, 8);
            arg0->unkDD = 0;
        } else {
            arg0->state = 0xC;
            arg0->anim = 9;
            arg0->animFrame = ((Entry *)arg0->animTable)[9].unk0;
            Obj_Countdown_800558AC(arg0, 0x1E);
            arg0->unkDD = 0;
        }
    } else if (arg0->unkDD != 0) {
        if ((arg0->contact >> 28) == 0xB) {
            obj = Collision_GetShape_800721D0((u16) arg0->contact & 0xFFF);
            kind = Collision_GetType_80072214((u16) arg0->contact & 0xFFF);
            if (((obj->unk24 & 0xFF00) != 0xD00) && (kind != 2)) {
                arg0->prevAnim = arg0->anim;
                arg0->anim = arg0->hitAnim;
                arg0->animFrame = ((Entry *)arg0->animTable)[arg0->anim].unk0;
                Zako_TakeHit_80052600(arg0);
                Zako_PlayHitFX_80052884(arg0);
                return 1;
            }
        }
    }
    return 0;
}
