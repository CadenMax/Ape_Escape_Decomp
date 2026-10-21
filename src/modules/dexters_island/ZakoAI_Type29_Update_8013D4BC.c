#include "ctx.h"
#include "zako.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern u8 D_800E78A2_zakoGenTrigger;

extern void Zako_WarpToPathPoint_80058658(Zako *, s32);
extern void Zako_FacePathPoint_8005868C(Zako *, s32);
extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern s16 ZakoAI_Type29_AnimSineSpeed_8013D2B8(Zako *, s32, s32);
extern s32 Zako_FollowPath_800585F0(Zako *, s32, s32, s32);
extern void ZakoAI_Type29_FaceAlongPath_8013D454(Zako *);
extern s32 ZakoAI_Type29_IsSpikeAboard_8013D3FC(Zako *);
extern void ZakoAI_Type29_Restart_8013D4A8(Zako *);
extern void Obj_ApplyVelocity_80055510(Zako *);
extern void ZakoAI_Type29_SetRidePoint_8013D3D0(Zako *);

// A path-following carrier. Like 030000's Type 0x0B it writes a ride point to D_800E7860_zakoGen, but at its own x/z and rootTrans y - 0xAA (Type 0x0B's is 150 behind it, y - 0xB4). It waits for the ZAKO generator trigger D_800E78A2_zakoGenTrigger (set by Zako_TriggerGenerator; callers include Mechanism_GeneratorTriggerUpdate), stops on reaching path point 2 (pathIdx then 3) until Spike is aboard, then follows the path to its last point and heads back to point 2.
void ZakoAI_Type29_Update_8013D4BC(Zako *obj) {
    if (!((obj->flags.w >> 3) & 1)) {
        obj->turnSpeed = 0x16;
        obj->collFlags = -0x4000;
        obj->flags.w &= ~0x1000;
        obj->pathIdx = 0;
        obj->radius = 0;
        obj->attack = 0;

        if (obj->pathLen != 0) {
            Zako_WarpToPathPoint_80058658(obj, 0);
            Zako_FacePathPoint_8005868C(obj, 1);
            obj->homeY = obj->posY -= 0x64;
        }

        obj->state = 1;
        obj->flags.w &= ~0x40;
        D_800EC410_game.roomObjs[obj->roomObj].sizeX = 0xFA;
        D_800EC410_game.roomObjs[obj->roomObj].sizeZ = 0xFA;
        obj->anim = 0;
        obj->animFrame = obj->animTable[0];
        obj->flags.w |= 8;
    }

    switch (obj->state) {
    case 1:
        if (D_800E78A2_zakoGenTrigger == 1) {
            obj->state = 2;
            Obj_Countdown_800558AC(obj, 0x28);
        }
        break;
    case 2:
        if (Obj_Countdown_800558AC(obj, -1) == 0) {
            if (Zako_FollowPath_800585F0(obj, ZakoAI_Type29_AnimSineSpeed_8013D2B8(obj, 0x34, 8), 0, 0) != 0 && obj->pathIdx == 3) {
                obj->state = 3;
                ZakoAI_Type29_FaceAlongPath_8013D454(obj);
            }

            Obj_ApplyVelocity_80055510(obj);
        }
        break;
    case 3:
        if (ZakoAI_Type29_IsSpikeAboard_8013D3FC(obj) != 0) {
            obj->state = 4;
            Obj_Countdown_800558AC(obj, 0x1E);
        }
        break;
    case 4:
        if (Obj_Countdown_800558AC(obj, -1) == 0) {
            obj->state = 5;
        }
        break;
    case 5:
        Zako_FollowPath_800585F0(obj, ZakoAI_Type29_AnimSineSpeed_8013D2B8(obj, 0x34, 8), 0, 0);

        if (obj->pathIdx == 0) {
            ZakoAI_Type29_Restart_8013D4A8(obj);
        }

        Obj_ApplyVelocity_80055510(obj);
        break;
    }

    ZakoAI_Type29_SetRidePoint_8013D3D0(obj);
}
