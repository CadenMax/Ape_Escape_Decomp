#include "ctx.h"
#include "zako.h"

typedef struct Entry {
    u16 start;                          // animTable entry start frame
    u16 unk2;
} Entry;

extern s32 D_80140D40_hittable;
extern u32 D_80140D2C_upperContact;
extern s32 D_80140CF4_satelliteCount;
extern s32 D_80140D44_rearmTimer;

extern void Zako_TakeHit_80052600(Zako *);
extern void Zako_PlayHitEffect_80052884(Zako *);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Zako_SetTypeModel_80052058(Zako *, s32);
extern void ZakoAI_Type56_SpawnType39_8013E83C(Zako *);
extern void ZakoAI_Type56_Remove_8013E88C(Zako *);
extern void ZakoAI_Type56_StartJuggle_8013E7C8(Zako *);
void ZakoAI_Type56_CheckHit_8013E8CC(Zako *obj) {
    if (D_80140D40_hittable != 0 && (D_80140D2C_upperContact >> 28) == 0xB) {
        obj->contact = D_80140D2C_upperContact;
        Zako_TakeHit_80052600(obj);
        Zako_PlayHitEffect_80052884(obj);
        Obj_PlaySE_80055424(obj, 0xAD);
        obj->contact = 0;

        if (obj->life < 13) {
            D_80140CF4_satelliteCount = 5;
        }

        if (obj->life == 0) {
            obj->anim = 0xB;
            obj->animFrame = ((Entry *)obj->animTable)[0xB].start;
        } else if (obj->state == 4 || obj->state == 5) {
            obj->anim = 9;
            obj->animFrame = ((Entry *)obj->animTable)[9].start;
            obj->prevAnim = 10;
        } else if (obj->state == 6 || obj->state == 7) {
            obj->anim = 1;
            obj->animFrame = ((Entry *)obj->animTable)[1].start;
            obj->prevAnim = 0;
        } else {
            obj->anim = 1;
            obj->animFrame = ((Entry *)obj->animTable)[1].start;
            obj->prevAnim = 4;
        }

        D_80140D40_hittable = 0;
        Zako_SetTypeModel_80052058(obj, 0xA5);
    } else if ((obj->flags.w >> 20) & 1) {
        obj->flags.w &= 0xFFEFFFFF;
        Zako_SetTypeModel_80052058(obj, 0x56);

        if (obj->life == 0) {
            ZakoAI_Type56_SpawnType39_8013E83C(obj);
            ZakoAI_Type56_Remove_8013E88C(obj);
        } else if (obj->state == 4 || obj->state == 5) {
            obj->state = 5;
            obj->countdown = 0;
        } else if (obj->state == 6 || obj->state == 7) {
            D_80140D44_rearmTimer = 30;
        } else {
            ZakoAI_Type56_StartJuggle_8013E7C8(obj);
        }
    }

    if (D_80140D44_rearmTimer != 0) {
        if (--D_80140D44_rearmTimer == 0) {
            D_80140D40_hittable = 1;
        }
    }
}
