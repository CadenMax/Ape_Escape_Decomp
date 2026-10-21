#include "ctx.h"
#include "player.h"
#include "zako.h"

typedef struct Anim { u16 start; u16 unk2; } Anim; // first frame of the animation
typedef struct Pos3 { u16 x; u16 unk2; u16 y; u16 unk6; u16 z; u16 unkA; } Pos3; // x / y / z: low halves of CollisionShape.x / y / z (0x00 / 0x04 / 0x08)

extern Player D_800EC2A0_player;
extern Pos3 *Collision_GetShape_800721D0(int);
extern int Collision_GetType_80072214(int);
extern int Zako_PlayerBehind_80056734(Zako *, int, int, int);
extern void Zako_TakeHit_80052600(Zako *);
extern void Zako_PlayHitEffect_80052884(Zako *);
extern void ZakoAI_Type3F_StopLoopSE_8013E8C4(Zako *);
extern void Obj_Countdown_800558AC(Zako *, int);
extern void Obj_TurnToward_8005687C(Zako *, s16, s16, s16, int);
extern void Sound_PlaySE_800878D0(int);
extern void Zako_SpawnDeflectSparks_8005746C(Zako *, s16, s16, s16);

void ZakoAI_Type3F_CheckHit_8013F4B4(Zako *z) {
    Pos3 *shape;

    if ((z->contact >> 28) != 0xB) {
        return;
    }

    if (z->life == 0) {
        return;
    }

    if (z->state == 6) {
        return;
    }

    shape = Collision_GetShape_800721D0((u16)z->contact & 0xFFF);

    if (Collision_GetType_80072214((u16)z->contact & 0xFFF) != 2 && Zako_PlayerBehind_80056734(z, 0xB4, 0, 0) != 0) {
        z->unk8F = 0;
        z->turnSpeed = 0x5B;
        Zako_TakeHit_80052600(z);
        Zako_PlayHitEffect_80052884(z);
        ZakoAI_Type3F_StopLoopSE_8013E8C4(z);

        if (z->life != 0) {
            z->state = 0x14;
            z->anim = z->hitAnim;
            z->animFrame = ((Anim *)z->animTable)[z->anim].start;
            z->prevAnim = z->anim;
        } else {
            z->state = 5;
            Obj_Countdown_800558AC(z, 0x1E);
            z->kbMode = 0;
        }

        Obj_TurnToward_8005687C(z, (s16)(z->posX - D_800EC2A0_player.posX), (s16)(z->posZ - D_800EC2A0_player.posZ), 0, 0x1000);
        return;
    }

    Sound_PlaySE_800878D0(0x67);
    Zako_SpawnDeflectSparks_8005746C(z, (s16)(shape->x - z->posX), (s16)(z->posY - shape->y), (s16)(shape->z - z->posZ));
}
