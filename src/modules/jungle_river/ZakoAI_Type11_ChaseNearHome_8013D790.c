#include "ctx.h"
#include "player.h"
#include "zako.h"

typedef struct AnimEntry {
    u16 start;                          // Zako.animTable entry: first frame
    u16 end;                            // Zako.animTable entry: last frame
} AnimEntry;

extern Player D_800EC2A0_player;
extern u16 D_800AE9D0_rand1;

extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Zako_MoveTowardPlayer_800555F8(Zako *, s32);
extern void Zako_WalkOnGround_80056364(Zako *, s32);
extern s16 Zako_AnimPhaseWave_80056030(Zako *, s32, s32, s32);
extern void Zako_MoveToPoint_80055738(Zako *, s32, s32, s32, s32);

void ZakoAI_Type11_ChaseNearHome_8013D790(Zako *this) {
    s32 dx;
    s32 dy;
    s32 dist;
    u16 frame;
    AnimEntry *entry;
    s16 ret;
    u32 tmp;

    dx = this->homeX - D_800EC2A0_player.posX;
    dy = this->homeZ - D_800EC2A0_player.posZ;
    dist = (dx * dx) + (dy * dy);
    if (dist < (s32) (this->areaRadius * this->areaRadius)) {
        frame = this->animFrame + 3;
        entry = (AnimEntry *) (this->anim * sizeof(AnimEntry) + (u32) this->animTable);
        this->animFrame = frame;

        if (frame >= entry->end) {
            this->animFrame = entry->start;
            Obj_PlaySE_80055424(this, 0xBB);
        }

        Zako_MoveTowardPlayer_800555F8(this, 0x13);
        Zako_WalkOnGround_80056364(this, 0x40);
        return;
    }

    if (dist >= 0x641) {
        ret = Zako_AnimPhaseWave_80056030(this, 0x28, 2, 0);
        Zako_MoveToPoint_80055738(this, this->homeX, 0, this->homeZ, ret);
        Zako_WalkOnGround_80056364(this, 0x40);

        if (this->animFrame == ((AnimEntry *)this->animTable + this->anim)->end - 1) {
            tmp = D_800AE9D0_rand1 * 5 + 1;
            D_800AE9D0_rand1 = tmp;

            if (((tmp >> 8) & 0xF) == 0) {
                this->animFrame = ((AnimEntry *)this->animTable + this->anim)->start;
            }
        }
    }
}
