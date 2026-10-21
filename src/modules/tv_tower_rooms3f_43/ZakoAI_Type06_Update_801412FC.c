#include "ctx.h"
#include "player.h"
#include "zako.h"

typedef struct Entry {
    u16 start;                          // first frame of the animation
    u16 unk2;
} Entry;

typedef struct Point {
    u16 x;
    u16 y;
    u16 z;
    u16 pad;
} Point;

extern Player D_800EC2A0_player;

extern void Zako_WarpToPathPoint_80058658(Zako *, s32);
extern void Zako_EmptyStub_80058154(Zako *, s16);
extern s32 Zako_FollowPath_800585F0(Zako *, s32, s32, s32);
extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern void Obj_ApplyVelocity_80055510(Zako *);
extern s32 ZakoAI_Type06_CheckAlert_80140FD4(Zako *);
extern void Obj_TurnToward_8005687C(Zako *, s16, s16, s32, s32);
extern s32 rsin(s32);
extern s16 rcos(s32);
extern void ZakoAI_Type06_SetFlashModel_8014102C(Zako *, s32);
extern s32 ZakoAI_Type06_CheckPlayerLeft_801412BC(Zako *);
extern void ZakoAI_Type06_Fire_80141214(Zako *);
extern void ZakoAI_Type06_ResetModel_80141290(Zako *);
extern void ZakoAI_Type06_CheckHit_8014124C(Zako *);

// ZAKO type 6 (level 22 only): follows its path; at each path point it stops, turns toward Spike, sweeps its heading back and forth and turns to the next point (states 2/4/5/6). Only while stopped, if Spike is within searchRadius of its home (SE 0x9E), it turns to him, flashes between models 6 and 0xC for 30 frames and fires one EnemyShot_Spawn kind-2 shot (SE 0xA0).
void ZakoAI_Type06_Update_801412FC(Zako *self) {
    Point *p;
    s16 d;

    if (((self->flags.w >> 3) & 1) == 0) {
        self->shadowSize = 0x64;
        self->turnSpeed = 0x5B;
        self->radius = 0x96;
        self->size = 0xA;
        self->weight = 0xA;
        self->attack = 0x201;
        self->collFlags = -0x7DFD;
        self->drops = 3;
        self->loopSE = -1;
        self->height = 0;
        self->unkA8 = 0;
        self->pathIdx = 0;
        self->flags.w &= ~0x1000;
        self->flags.w &= ~0x3000000;
        self->flags.w |= 0x2000000;
        Zako_WarpToPathPoint_80058658(self, 0);
        self->anim = 0;
        self->posY = self->homeY - 0x1A4;
        self->animFrame = ((Entry *)self->animTable)[0].start;
        self->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(self, self->radius);

    switch (self->state) {
    case 1:
        if (self->countdown != 0) {
            self->countdown--;
        }

        if (Zako_FollowPath_800585F0(self, 0x28, 1, 0) != 0 && self->countdown == 0) {
            self->state = 2;
            Obj_Countdown_800558AC(self, 0x28);
            self->turnLeft = 0;
        } else if (self->turnLeft == 0) {
            Obj_ApplyVelocity_80055510(self);
        }
        break;
    case 2:
        if (ZakoAI_Type06_CheckAlert_80140FD4(self) == 0 && Obj_Countdown_800558AC(self, -1) == 0) {
            self->state = 4;
            Obj_TurnToward_8005687C(self, D_800EC2A0_player.posX - self->posX, D_800EC2A0_player.posZ - self->posZ, 0, self->turnSpeed);
        }
        break;
    case 4:
        if (self->turnLeft == 0) {
            self->state = 5;
            self->orbitAngle = 0;
            self->turnStep = self->heading;
        }

        ZakoAI_Type06_CheckAlert_80140FD4(self);
        break;
    case 5:
        self->orbitAngle += 0x5B;
        if (self->orbitAngle > 0x1000) {
            self->orbitAngle = self->orbitAngle % 0x1000;
            self->state = 6;
            p = &((Point *)self->path)[self->pathIdx];
            Obj_TurnToward_8005687C(self, p->x - self->posX, p->z - self->posZ, 0, self->turnSpeed);
        } else {
            d = (((rsin(self->orbitAngle) << 10) >> 12) + 0x1000) % 0x1000;
            self->heading = (self->turnStep + d + 0x1000) % 0x1000;
            self->dir.vx = rcos(self->heading);
            self->dir.vz = rsin(self->heading);
            ZakoAI_Type06_CheckAlert_80140FD4(self);
        }
        break;
    case 6:
        if (self->turnLeft == 0) {
            self->state = 1;
        }

        ZakoAI_Type06_CheckAlert_80140FD4(self);
        break;
    case 3:
        self->unk8F ^= 1;
        ZakoAI_Type06_SetFlashModel_8014102C(self, self->unk8F);
        Obj_TurnToward_8005687C(self, D_800EC2A0_player.posX - self->posX, D_800EC2A0_player.posZ - self->posZ, 0, 0xB6);

        if (ZakoAI_Type06_CheckPlayerLeft_801412BC(self) == 0 && Obj_Countdown_800558AC(self, -1) == 0) {
            self->state = 7;
            ZakoAI_Type06_Fire_80141214(self);
            ZakoAI_Type06_ResetModel_80141290(self);
        }
        break;
    case 7:
        if ((self->contact >> 28) == 6) {
            self->state = 1;
            Obj_Countdown_800558AC(self, 0x2D);
        } else if (Zako_FollowPath_800585F0(self, 0x28, 1, 0) != 0) {
            self->state = 2;
            Obj_Countdown_800558AC(self, 0x28);
            self->turnLeft = 0;
        } else {
            Obj_ApplyVelocity_80055510(self);
        }
        break;
    }

    ZakoAI_Type06_CheckHit_8014124C(self);
}
