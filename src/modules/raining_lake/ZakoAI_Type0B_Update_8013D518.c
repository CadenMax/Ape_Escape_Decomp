#include "ctx.h"
#include "zako.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;

extern void Zako_WarpToPathPoint_80058658(Zako *, s32);
extern void Zako_FacePathPoint_8005868C(Zako *, s32);
extern void ZakoAI_Type0B_SetRidePoint_8013D3B8(Zako *);
extern s16 ZakoAI_Type0B_EmitBehind_8013D000(Zako *);
extern s32 ZakoAI_Type0B_AnimSineSpeed_8013D0B0(Zako *, s32, s32);
extern void Zako_FollowPath_800585F0(Zako *, s16, s16, s16);
extern void Obj_ApplyVelocity_80055510(Zako *);
extern void ZakoAI_Type0B_ReactToRider_8013D294(Zako *);
extern void ZakoAI_Type0B_AddFrontHitSphere_8013D430(Zako *);

// Type 0x0B in Raining Lake follows its patrol path at a speed that swings between 8 and 20 with the animation. It carries its room object (sizeX/Z 0xFA), and it reacts (anim 1, SE 0xAD) when Spike steps onto or off the point 150 units behind its centre.
void ZakoAI_Type0B_Update_8013D518(Zako *z) {
    if (!((z->flags.w >> 3) & 1)) {
        z->collFlags = -0x4000;
        z->pathIdx = 0;
        z->radius = 0;
        z->attack = 0;
        z->flags.w &= ~0x1000;
        z->flags.w &= ~1;

        if (z->pathLen != 0) {
            Zako_WarpToPathPoint_80058658(z, 0);
            Zako_FacePathPoint_8005868C(z, 1);
        }

        z->flags.w |= 0x40;
        D_800EC410_game.roomObjs[z->roomObj].sizeX = 0xFA;
        D_800EC410_game.roomObjs[z->roomObj].sizeZ = 0xFA;
        z->anim = 0;
        z->animFrame = *z->animTable;
        z->flags.w |= 8;
    }

    ZakoAI_Type0B_SetRidePoint_8013D3B8(z);
    ZakoAI_Type0B_EmitBehind_8013D000(z);
    Zako_FollowPath_800585F0(z, ZakoAI_Type0B_AnimSineSpeed_8013D0B0(z, 0x14, 8), 0, 0);
    Obj_ApplyVelocity_80055510(z);
    ZakoAI_Type0B_ReactToRider_8013D294(z);
    ZakoAI_Type0B_AddFrontHitSphere_8013D430(z);
}
