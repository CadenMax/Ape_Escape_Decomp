#include "ctx.h"
#include "zako.h"

typedef struct AnimFrame {
    u16 start;                          // animTable entry: first frame
    u16 end;                            // animTable entry: last frame
} AnimFrame;

extern void Zako_WarpToPathPoint_80058658(Zako *, s32);
extern void Zako_FacePathPoint_8005868C(Zako *, s32);
extern void Zako_EmptyStub_80058154(Zako *, s32);
extern void Zako_SpawnType_80056BE4(s32, s32 *, s32);
extern void Zako_SetStateAnim_80056E70(Zako *, s32, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);

// ZAKO type 0x55: at setup warps to path point 0 and faces point 1; monkeySignal 1 plays anim 4 and SE 0x77 and, in state 1 only, spawns a type 0x6F 0x190 up and ahead; signal 3 plays anim 3 unless it is in state 1.
void ZakoAI_Type55_Update_8013DCE4(Zako *z) {
    s32 pos[3];
    s32 anim;

    if (!((z->flags.w >> 3) & 1)) {
        z->attack = 0;
        z->collFlags = -0x3EFF;
        z->shadowSize = 0;

        if (z->pathLen != 0) {
            Zako_WarpToPathPoint_80058658(z, 0);
            Zako_FacePathPoint_8005868C(z, 1);
        }

        z->anim = 2;
        z->animFrame = ((AnimFrame *)z->animTable)[2].start;
        z->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(z, z->radius);

    switch (z->monkeySignal) {
    case 1:
        if (z->state == 1) {
            pos[0] = z->posX + ((z->dir.vx * 25) >> 9);
            pos[1] = z->posY - 0x190;
            pos[2] = z->posZ + ((z->dir.vz * 25) >> 9);
            Zako_SpawnType_80056BE4(0x6F, pos, z->slot);
        }

        Zako_SetStateAnim_80056E70(z, 2, 4);
        Obj_PlaySE_80055424(z, 0x77);
        break;
    case 3:
        if (z->state != 1) {
            Zako_SetStateAnim_80056E70(z, 2, 3);
        }
        break;
    }

    z->monkeySignal = 0;

    if (z->state == 2) {
        anim = z->anim;
        if (z->animFrame >= ((AnimFrame *)z->animTable)[anim].end) {
            switch (anim) {
            case 1:
            case 3:
                z->state = 1;
                z->anim = 2;
                z->animFrame = ((AnimFrame *)z->animTable)[2].start;
                break;
            case 4:
                z->anim = 1;
                z->animFrame = ((AnimFrame *)z->animTable)[1].start;
                break;
            }
        }
    }
}
