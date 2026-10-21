#include "ctx.h"
#include "zako.h"

typedef struct Entry {
    u16 start;                          // first frame of the animation
    u16 end;                            // last frame of the animation
} Entry;

extern u16 D_800AE9D0_rand1;
extern s32 D_80141BA8_type34Se[];

extern void Obj_TurnToward_8005687C(Zako *, s16, s16, s32, s32);
extern s32 ZakoAI_Type34_SeesPlayer_8013E044(Zako *);
extern void ZakoAI_Type34_AttackNear_8013DE8C(Zako *);
extern void ZakoAI_Type34_Patrol_8013DF50(Zako *);
extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);

void ZakoAI_Type34_Update_8013E0D0(Zako *z) {
    s16 *p;
    s16 *q;
    u32 r;
    Entry *e;

    if (((z->flags.w >> 3) & 1) == 0) {
        z->shadowSize = 0x32;
        z->turnSpeed = 0x16;
        e = ((Entry *)z->animTable);
        // four nested do/while(0) (fewer is not enough): keep z->path loaded here and reloaded for q; needed for the byte match
        do { do { do { do { p = ((s16 *)z->path); } while (0); } while (0); } while (0); } while (0);
        z->pathIdx = 0;
        z->anim = 0;
        z->animFrame = e->start;
        z->posX = p[0];
        z->posY = p[1];
        z->posZ = p[2];
        q = ((s16 *)z->path);
        Obj_TurnToward_8005687C(z, q[4] - z->posX, q[6] - z->posZ, 0, z->turnSpeed);
        z->flags.w |= 8;
    }

    switch (z->state) {
    case 1:
        if (ZakoAI_Type34_SeesPlayer_8013E044(z)) {
            z->state = 2;
            z->anim = 1;
            z->animFrame = ((Entry *)z->animTable)[1].start;
        }
        break;
    case 2:
        if (z->animFrame >= ((Entry *)z->animTable)[z->anim].end) {
            z->state = 3;
            z->anim = 2;
            z->animFrame = ((Entry *)z->animTable)[2].start;
        }
        break;
    case 3:
        ZakoAI_Type34_AttackNear_8013DE8C(z);
        ZakoAI_Type34_Patrol_8013DF50(z);

        if (Obj_Countdown_800558AC(z, -1) == 0) {
            { s32 *tb = D_80141BA8_type34Se; r = D_800AE9D0_rand1 * 5 + 1; D_800AE9D0_rand1 = r; Obj_PlaySE_80055424(z, tb[(r >> 8) & 1]); }
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            Obj_Countdown_800558AC(z, (D_800AE9D0_rand1 >> 11) + 0x1E);
        }
        break;
    case 4:
        if (z->animFrame >= ((Entry *)z->animTable)[z->anim].end) {
            z->state = 5;
            z->anim = 0;
            z->animFrame = ((Entry *)z->animTable)->start;
            Obj_TurnToward_8005687C(z, -z->dir.vx, -z->dir.vz, 0, z->turnSpeed);
        }
        break;
    case 5:
        if (z->turnLeft == 0) {
            z->state = 1;
        }
        break;
    }
}
