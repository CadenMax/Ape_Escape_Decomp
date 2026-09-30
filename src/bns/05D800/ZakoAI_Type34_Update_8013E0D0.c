#include "ctx.h"
#include "zako.h"

typedef struct Entry {
    u16 unk0;
    u16 unk2;
} Entry;

extern u16 D_800AE9D0_rand1;
extern s32 D_80141BA8_type34Se[];

extern void Obj_TurnToward_8005687C(Zako *, s16, s16, s32, s32);
extern s32 ZakoAI_Type34_SeesPlayer_8013E044(Zako *);
extern void ZakoAI_Type34_AttackNear_8013DE8C(Zako *);
extern void ZakoAI_Type34_Patrol_8013DF50(Zako *);
extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);

void ZakoAI_Type34_Update_8013E0D0(Zako *arg0) {
    s16 *p;
    s16 *q;
    u32 r;
    Entry *e;

    if (((arg0->flags.w >> 3) & 1) == 0) {
        arg0->shadowSize = 0x32;
        arg0->turnSpeed = 0x16;
        e = ((Entry *)arg0->animTable);
        do { do { do { do { p = ((s16 *)arg0->path); } while (0); } while (0); } while (0); } while (0);
        arg0->pathIdx = 0;
        arg0->anim = 0;
        arg0->animFrame = e->unk0;
        arg0->posX = p[0];
        arg0->posY = p[1];
        arg0->posZ = p[2];
        q = ((s16 *)arg0->path);
        Obj_TurnToward_8005687C(arg0, q[4] - arg0->posX, q[6] - arg0->posZ, 0, arg0->turnSpeed);
        arg0->flags.w |= 8;
    }
    switch (arg0->state) {
    case 1:
        if (ZakoAI_Type34_SeesPlayer_8013E044(arg0)) {
            arg0->state = 2;
            arg0->anim = 1;
            arg0->animFrame = ((Entry *)arg0->animTable)[1].unk0;
        }
        break;
    case 2:
        if (arg0->animFrame >= ((Entry *)arg0->animTable)[arg0->anim].unk2) {
            arg0->state = 3;
            arg0->anim = 2;
            arg0->animFrame = ((Entry *)arg0->animTable)[2].unk0;
        }
        break;
    case 3:
        ZakoAI_Type34_AttackNear_8013DE8C(arg0);
        ZakoAI_Type34_Patrol_8013DF50(arg0);
        if (Obj_Countdown_800558AC(arg0, -1) == 0) {
            { s32 *tb = D_80141BA8_type34Se; r = D_800AE9D0_rand1 * 5 + 1; D_800AE9D0_rand1 = r; Obj_PlaySE_80055424(arg0, tb[(r >> 8) & 1]); }
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            Obj_Countdown_800558AC(arg0, (D_800AE9D0_rand1 >> 11) + 0x1E);
        }
        break;
    case 4:
        if (arg0->animFrame >= ((Entry *)arg0->animTable)[arg0->anim].unk2) {
            arg0->state = 5;
            arg0->anim = 0;
            arg0->animFrame = ((Entry *)arg0->animTable)->unk0;
            Obj_TurnToward_8005687C(arg0, -arg0->dir.vx, -arg0->dir.vz, 0, arg0->turnSpeed);
        }
        break;
    case 5:
        if (arg0->turnLeft == 0) {
            arg0->state = 1;
        }
        break;
    }
}
