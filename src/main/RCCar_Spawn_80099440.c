#include "ctx.h"
#include "player.h"
#include "rccar.h"

extern RCCar D_800F5AE0_rcCar;
extern Player D_800EC2A0_player;

extern s32 Gadget_CanUse_8007CAA8(s32);
extern void RCCar_Remove_8009954C(void);
extern void Collision_Set_80071EA4(s32, void *, void *);

void RCCar_Spawn_80099440(s32 arg0, s32 arg1, s32 arg2) {
    RCCar *p;

    if (Gadget_CanUse_8007CAA8(7) != 0) {
        p = &D_800F5AE0_rcCar;
        if (p->active != 0) {
            if (p->spawnTimer > 0) {
                return;
            }
            RCCar_Remove_8009954C();
        }
        p->active = 1;
        p->posX = arg0;
        p->posZ = arg2;
        p->posY = arg1;
        p->moveX = 0;
        p->moveY = 0;
        p->moveZ = 0;
        p->dir = D_800EC2A0_player.dir;
        p->up = D_800EC2A0_player.unk68;
        p->unk44 = 0x40;
        p->height = 0x40;
        p->contact = 0;
        Collision_Set_80071EA4(2, &p->posX, p);
        p->spawnTimer = 0xA;
    }
}
