#include "ctx.h"
#include "zako.h"

typedef struct AnimFrame {
    u16 start;                          // Zako.animTable entry: first frame
    u16 end;                            // Zako.animTable entry: last frame
} AnimFrame;

extern void Zako_SpawnType_80056BE4(s32, s32, s32);
extern void Zako_FacePathPoint_8005868C(Zako *, s32);
extern void Zako_EmptyStub_80058154(Zako *, s32);
extern void ZakoAI_Type54_CheckHit_8013D000(Zako *);

// Spawns a type 0x3B companion. A contact of kind 0xB (an attack shape) plays its hit anim (SE 0xAC) and sets status = 1 while it lasts.
void ZakoAI_Type54_Update_8013D04C(Zako *obj) {
    if (!((obj->flags.w >> 3) & 1)) {
        obj->radius = 0x118;
        obj->collFlags = -0x4000;
        obj->shadowSize = 0;
        obj->flags.w &= ~0x1000;
        obj->height = -0x12C;
        obj->flags.w = (obj->flags.w & 0xFCFFFFFF) | 0x01000000;
        Zako_SpawnType_80056BE4(0x3B, 0, obj->slot);
        obj->anim = 0;
        obj->animFrame = ((AnimFrame *)obj->animTable)->start;

        if (obj->pathLen != 0) {
            Zako_FacePathPoint_8005868C(obj, 1);
        }

        obj->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(obj, obj->radius);

    switch (obj->state) {
    case 1:
        ZakoAI_Type54_CheckHit_8013D000(obj);
        break;
    case 2:
        obj->status = 1;

        if (((AnimFrame *)obj->animTable)[obj->anim].start + 0x14 < obj->animFrame) {
            ZakoAI_Type54_CheckHit_8013D000(obj);
        }

        if (obj->animFrame >= ((AnimFrame *)obj->animTable)[obj->anim].end) {
            obj->state = 1;
            obj->anim = 0;
            obj->animFrame = ((AnimFrame *)obj->animTable)->start;
        }
        break;
    }
}
