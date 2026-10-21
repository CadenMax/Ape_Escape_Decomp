#include "ctx.h"
#include "zako.h"
#include "game.h"

typedef struct Entry {
    u16 start;                          // animTable entry start frame
    u16 end;                            // animTable entry end frame
} Entry;

extern Game D_800EC410_game;
extern s32 D_80141868_type36FireSignal;
extern u16 D_800AE9D2_rand2;

extern s32 Zako_AllocAttachPoint_80057160(Zako *, s32, s32);
extern void Zako_SpawnType_80056BE4(s32, s32, s32);
extern void Zako_EmptyStub_80058154(Zako *, s32);
extern void ZakoAI_Type36_CheckSignal_8013FB40(Zako *);
extern void Zako_TurnToPlayer_8005698C(Zako *);
extern s32 ZakoAI_Type36_CheckSpikeHit_8013FA50(Zako *);
extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern s32 Zako_IsPlayerOutOfRange_8005656C(Zako *, s32, s32, s32, s32);
extern void ZakoAI_Type36_FireShot_8013F878(Zako *, s32);
extern void Effect_Spawn_80069918(s32, SVECTOR *);
extern void ZakoAI_Type36_PushSphere_8013F790(Zako *);

#define RAND1() (t = D_800AE9D2_rand2 * 5 + 1, D_800AE9D2_rand2 = t, t >> 8)

void ZakoAI_Type36_Update_8013FB7C(Zako *obj) {
    SVECTOR v;
    u16 t;

    if (!((obj->flags.w >> 3) & 1)) {
        obj->turnSpeed = 0x16;
        obj->radius = 0xC8;
        obj->height = 0x190;
        obj->weight = 0xA;
        obj->shadowSize = 0;
        obj->flags.w &= ~0x1000;
        obj->life = 0x14;
        obj->flags.w |= 0x2000;
        obj->attach0 = Zako_AllocAttachPoint_80057160(obj, 1, 1);
        Zako_SpawnType_80056BE4(0x3B, 0, obj->slot);
        obj->state = 1;
        obj->anim = 0;
        obj->animFrame = ((Entry *)obj->animTable)[0].start;
        obj->unkDE = 0;
        obj->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(obj, obj->radius);
    ZakoAI_Type36_CheckSignal_8013FB40(obj);

    switch (obj->state) {
    case 1:
        Zako_TurnToPlayer_8005698C(obj);

        if (ZakoAI_Type36_CheckSpikeHit_8013FA50(obj) == 0 && Obj_Countdown_800558AC(obj, -1) == 0 &&
            Zako_IsPlayerOutOfRange_8005656C(obj, obj->posX, obj->posY, obj->posZ, 0xC00) == 0) {
            obj->state = 4;
            D_80141868_type36FireSignal = 0;
        }
        break;
    case 4:
        Zako_TurnToPlayer_8005698C(obj);

        if (ZakoAI_Type36_CheckSpikeHit_8013FA50(obj) == 0 && D_80141868_type36FireSignal != 0) {
            obj->state = 2;
            obj->anim = 1;
            obj->animFrame = ((Entry *)obj->animTable)[1].start;
            obj->unk8F = 0;
        }
        break;
    case 2:
        Zako_TurnToPlayer_8005698C(obj);
        ZakoAI_Type36_FireShot_8013F878(obj, obj->animFrame - ((Entry *)obj->animTable)[obj->anim].start - 1);

        if (ZakoAI_Type36_CheckSpikeHit_8013FA50(obj) == 0 && obj->animFrame >= ((Entry *)obj->animTable)[obj->anim].end) {
            if (++obj->unk8F >= 3) {
                obj->state = 1;
                obj->anim = 0;
                obj->animFrame = ((Entry *)obj->animTable)[0].start;
                Obj_Countdown_800558AC(obj, 0x5A);
            }
        }
        break;
    case 3:
        obj->status = 1;

        if (D_800EC410_game.frame % 40 < 5) {
            v.vx = (u16)obj->posX + (RAND1() - 0x80) * 2;
            v.vy = (u16)obj->posY - RAND1() - 0x64;
            v.vz = (u16)obj->posZ + (RAND1() - 0x80) * 2;
            Effect_Spawn_80069918(7, &v);
        }
        break;
    case 5:
        if (obj->animFrame >= ((Entry *)obj->animTable)[obj->anim].end) {
            obj->state = 1;
            obj->anim = 0;
            obj->animFrame = ((Entry *)obj->animTable)[0].start;
        }
        break;
    }

    ZakoAI_Type36_PushSphere_8013F790(obj);
}
