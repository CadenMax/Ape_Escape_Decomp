#include "ctx.h"
#include "zako.h"

typedef struct Entry {
    u16 start;                          // animTable entry start frame
    u16 unk2;
} Entry;

extern s32 D_800EC2C8_playerPosY;
extern s32 D_80140D50_regroupFlag;
extern s32 D_80140D48_type39Spawned;

extern s32 SpecterLand_FightOver_8013D280(void);
extern void Zako_Kill_80051EB8(Zako *, s32);
extern void Zako_EmptyStub_80058154(Zako *, s32);
extern void ZakoAI_Type22_CheckRegroup_8014001C(Zako *);
extern void Zako_TurnToPlayer_8005698C(Zako *);
extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern s32 ZakoAI_Type22_NearType39_8013FE5C(Zako *, s32);
extern void ZakoAI_Type22_PickOrbitSide_8013FEF0(Zako *);
extern void Zako_OrbitHome_80055E8C(Zako *, s32);
extern void Zako_WalkSnap_80055480(Zako *);
extern void ZakoAI_Type22_Dust_8013FEB0(Zako *);
extern void ZakoAI_Type22_JoinOrbit_8013FF58(Zako *);
// ZAKO type 0x22: circles the type 0x39 home once it exists; removed when the fight is over.
void ZakoAI_Type22_Update_80140070(Zako *obj) {
    s32 d;

    if (!((obj->flags.w >> 3) & 1)) {
        obj->shadowSize = 100;
        obj->turnSpeed = 0xB6;
        obj->state = 1;
        obj->anim = 0;
        obj->flags.w &= ~0x1000;
        D_80140D50_regroupFlag = 0;
        obj->animFrame = ((Entry *)obj->animTable)[0].start;
        obj->flags.w |= 8;
    }

    d = D_800EC2C8_playerPosY - obj->posY;
    if ((d >= 0 ? d : obj->posY - D_800EC2C8_playerPosY) < 0x600) {
        obj->size = 10;
    } else {
        obj->size = 0;
    }

    if (SpecterLand_FightOver_8013D280() != 0) {
        Zako_Kill_80051EB8(obj, 0);
        return;
    }

    Zako_EmptyStub_80058154(obj, obj->radius);
    ZakoAI_Type22_CheckRegroup_8014001C(obj);

    switch (obj->state) {
    case 1:
        Zako_TurnToPlayer_8005698C(obj);

        if (D_80140D48_type39Spawned != 0) {
            ZakoAI_Type22_JoinOrbit_8013FF58(obj);
        }
        break;
    case 2:
        Zako_TurnToPlayer_8005698C(obj);

        if (Obj_Countdown_800558AC(obj, -1) == 0) {
            if (ZakoAI_Type22_NearType39_8013FE5C(obj, 0) != 0) {
                obj->state = 3;
                obj->anim = 2;
                obj->animFrame = ((Entry *)obj->animTable)[2].start;
            }
        }
        break;
    case 3:
        if (ZakoAI_Type22_NearType39_8013FE5C(obj, 0x12C) != 0) {
            ZakoAI_Type22_PickOrbitSide_8013FEF0(obj);
            Zako_OrbitHome_80055E8C(obj, 0x28);
            Zako_WalkSnap_80055480(obj);
            ZakoAI_Type22_Dust_8013FEB0(obj);
        } else {
            ZakoAI_Type22_JoinOrbit_8013FF58(obj);
        }
        break;
    }
}
