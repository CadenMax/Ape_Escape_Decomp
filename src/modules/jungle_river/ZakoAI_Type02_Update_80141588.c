#include "ctx.h"
#include "zako.h"

typedef struct Entry {
    u16 start;                          // Zako.animTable entry: first frame
    u16 end;                            // Zako.animTable entry: last frame
} Entry;

extern void Zako_EmptyStub_80058154(Zako *, s32);
extern void ZakoAI_Type02_SnoutPuff_801413F8(Zako *);
extern void ZakoAI_Type02_FacePlayerOrHome_80141504(Zako *);
extern void ZakoAI_Type02_StartLeap_801412C4(Zako *);
extern void ZakoAI_Type02_PlaySENear_801413AC(Zako *, s32);
extern s32 Zako_UpdateLeap_800572EC(Zako *);
extern s32 Zako_AddHitSphereNear_80058240(Zako *, s32, s16, s16, s16, s32, s32);
extern void Obj_ApplyVelocity_80055510(Zako *);
// ZAKO type 2 (D_800AF430_zakoHandlers[2]): hopper that faces Spike while he is within areaRadius of its home (else turns toward home) and leaps forward along its facing.
void ZakoAI_Type02_Update_80141588(Zako *obj) {
    if (!((obj->flags.w >> 3) & 1)) {
        obj->shadowSize = 100;
        obj->turnSpeed = 0x5B;
        obj->hitAnim = 1;
        obj->radius = 0x5A;
        obj->height = 0xA0;
        obj->size = 5;
        obj->drops = 1;
        obj->state = 1;
        obj->anim = 0;
        obj->animFrame = ((Entry *)obj->animTable)[0].start;
        obj->animFrame = ((Entry *)obj->animTable)[obj->anim].start + (obj->slot * 17) % (((Entry *)obj->animTable)[obj->anim].end - ((Entry *)obj->animTable)[obj->anim].start);
        obj->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(obj, obj->radius);

    switch (obj->state) {
    case 1:
        ZakoAI_Type02_SnoutPuff_801413F8(obj);
        ZakoAI_Type02_FacePlayerOrHome_80141504(obj);

        if (obj->animFrame >= ((Entry *)obj->animTable)[obj->anim].end) {
            obj->state = 2;
            obj->anim = 2;
            obj->animFrame = ((Entry *)obj->animTable)[2].start;
        }
        break;
    case 2:
        ZakoAI_Type02_FacePlayerOrHome_80141504(obj);

        if (obj->animFrame >= ((Entry *)obj->animTable)[obj->anim].start + 7) {
            ZakoAI_Type02_StartLeap_801412C4(obj);
        }
        break;
    case 3:
        if (++obj->unk8F == 2) {
            ZakoAI_Type02_PlaySENear_801413AC(obj, 0x68);
        }

        if (Zako_UpdateLeap_800572EC(obj) != 0) {
            obj->state = 4;
            obj->velY = 0;
            obj->velX >>= 1;
            obj->velZ >>= 1;
            ZakoAI_Type02_PlaySENear_801413AC(obj, 0x47);
        }

        if (((Entry *)obj->animTable)[obj->anim].start + 0x1E < obj->animFrame) {
            Zako_AddHitSphereNear_80058240(obj, 0x6E, obj->posX, obj->posY - 0x50, obj->posZ, 0xA01, 0x203);
        }
        break;
    case 4:
        Obj_ApplyVelocity_80055510(obj);

        if (obj->animFrame >= ((Entry *)obj->animTable)[obj->anim].end) {
            obj->state = 1;
            obj->anim = 0;
            obj->animFrame = ((Entry *)obj->animTable)[0].start;
        }
        break;
    }
}
