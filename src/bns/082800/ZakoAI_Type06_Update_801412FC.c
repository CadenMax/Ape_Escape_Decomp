#include "ctx.h"
#include "player.h"
#include "zako.h"

typedef struct Entry {
    u16 unk0;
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
extern void func_80058154(Zako *, s16);
extern s32 Zako_FollowPath_800585F0(Zako *, s32, s32, s32);
extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern void Obj_ApplyVelocity_80055510(Zako *);
extern s32 ZakoAI_Type06_CheckAlert_80140FD4(Zako *);
extern void Obj_TurnToward_8005687C(Zako *, s16, s16, s32, s32);
extern s32 func_8002FB70(s32);
extern s16 func_8002FC40(s32);
extern void ZakoAI_Type06_SetFlashModel_8014102C(Zako *, s32);
extern s32 ZakoAI_Type06_CheckPlayerLeft_801412BC(Zako *);
extern void ZakoAI_Type06_Fire_80141214(Zako *);
extern void ZakoAI_Type06_ResetModel_80141290(Zako *);
extern void ZakoAI_Type06_CheckHit_8014124C(Zako *);

// ZAKO type 6 (level 22 only): patrols its path; when Spike comes in range it turns to him, flashes between models 6 and 0xC, and fires one Weapon_Spawn shot (SE 0xA0).
void ZakoAI_Type06_Update_801412FC(Zako *arg0) {
    Point *p;
    s16 d;

    if (((arg0->flags.w >> 3) & 1) == 0) {
        arg0->shadowSize = 0x64;
        arg0->turnSpeed = 0x5B;
        arg0->radius = 0x96;
        arg0->size = 0xA;
        arg0->weight = 0xA;
        arg0->attack = 0x201;
        arg0->collFlags = -0x7DFD;
        arg0->drops = 3;
        arg0->loopSE = -1;
        arg0->viewRadius = 0;
        arg0->unkA8 = 0;
        arg0->pathIdx = 0;
        arg0->flags.w &= ~0x1000;
        arg0->flags.w &= ~0x3000000;
        arg0->flags.w |= 0x2000000;
        Zako_WarpToPathPoint_80058658(arg0, 0);
        arg0->anim = 0;
        arg0->posY = arg0->homeY - 0x1A4;
        arg0->animFrame = ((Entry *)arg0->animTable)[0].unk0;
        arg0->flags.w |= 8;
    }
    func_80058154(arg0, arg0->radius);
    switch (arg0->state) {
    case 1:
        if (arg0->countdown != 0) {
            arg0->countdown--;
        }
        if (Zako_FollowPath_800585F0(arg0, 0x28, 1, 0) != 0 && arg0->countdown == 0) {
            goto start;
        }
        if (arg0->turnLeft == 0) {
            goto idle;
        }
        break;
    case 2:
        if (ZakoAI_Type06_CheckAlert_80140FD4(arg0) == 0 && Obj_Countdown_800558AC(arg0, -1) == 0) {
            arg0->state = 4;
            Obj_TurnToward_8005687C(arg0, D_800EC2A0_player.posX - arg0->posX, D_800EC2A0_player.posZ - arg0->posZ, 0, arg0->turnSpeed);
        }
        break;
    case 4:
        if (arg0->turnLeft == 0) {
            arg0->state = 5;
            arg0->orbitAngle = 0;
            arg0->turnStep = arg0->heading;
        }
        ZakoAI_Type06_CheckAlert_80140FD4(arg0);
        break;
    case 5:
        arg0->orbitAngle += 0x5B;
        if (arg0->orbitAngle > 0x1000) {
            arg0->orbitAngle = arg0->orbitAngle % 0x1000;
            arg0->state = 6;
            p = &((Point *)arg0->path)[arg0->pathIdx];
            Obj_TurnToward_8005687C(arg0, p->x - arg0->posX, p->z - arg0->posZ, 0, arg0->turnSpeed);
        } else {
            d = (((func_8002FB70(arg0->orbitAngle) << 10) >> 12) + 0x1000) % 0x1000;
            arg0->heading = (arg0->turnStep + d + 0x1000) % 0x1000;
            arg0->dir.vx = func_8002FC40(arg0->heading);
            arg0->dir.vz = func_8002FB70(arg0->heading);
            ZakoAI_Type06_CheckAlert_80140FD4(arg0);
        }
        break;
    case 6:
        if (arg0->turnLeft == 0) {
            arg0->state = 1;
        }
        ZakoAI_Type06_CheckAlert_80140FD4(arg0);
        break;
    case 3:
        arg0->unk8F ^= 1;
        ZakoAI_Type06_SetFlashModel_8014102C(arg0, arg0->unk8F);
        Obj_TurnToward_8005687C(arg0, D_800EC2A0_player.posX - arg0->posX, D_800EC2A0_player.posZ - arg0->posZ, 0, 0xB6);
        if (ZakoAI_Type06_CheckPlayerLeft_801412BC(arg0) == 0 && Obj_Countdown_800558AC(arg0, -1) == 0) {
            arg0->state = 7;
            ZakoAI_Type06_Fire_80141214(arg0);
            ZakoAI_Type06_ResetModel_80141290(arg0);
        }
        break;
    case 7:
        if ((arg0->contact >> 28) == 6) {
            arg0->state = 1;
            Obj_Countdown_800558AC(arg0, 0x2D);
        } else if (Zako_FollowPath_800585F0(arg0, 0x28, 1, 0) != 0) {
        start:
            arg0->state = 2;
            Obj_Countdown_800558AC(arg0, 0x28);
            arg0->turnLeft = 0;
        } else {
        idle:
            Obj_ApplyVelocity_80055510(arg0);
        }
        break;
    }
    ZakoAI_Type06_CheckHit_8014124C(arg0);
}
