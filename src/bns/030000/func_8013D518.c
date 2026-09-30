#include "ctx.h"
#include "zako.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410;

extern void Zako_WarpToPathPoint_80058658(Zako *, s32);
extern void Zako_FacePathPoint_8005868C(Zako *, s32);
extern void func_8013D3B8(Zako *);
extern s16 func_8013D000(Zako *);
extern s32 func_8013D0B0(Zako *, s32, s32);
extern void Zako_FollowPath_800585F0(Zako *, s16, s16, s16);
extern void Obj_ApplyVelocity_80055510(Zako *);
extern void func_8013D294(Zako *);
extern void func_8013D430(Zako *);

void func_8013D518(Zako *arg0) {
    if (!((arg0->flags.w >> 3) & 1)) {
        arg0->unk4A = -0x4000;
        arg0->pathIdx = 0;
        arg0->unk44 = 0;
        arg0->unk48 = 0;
        arg0->flags.w &= ~0x1000;
        arg0->flags.w &= ~1;
        if (arg0->pathLen != 0) {
            Zako_WarpToPathPoint_80058658(arg0, 0);
            Zako_FacePathPoint_8005868C(arg0, 1);
        }
        arg0->flags.w |= 0x40;
        D_800EC410.roomObjs[arg0->unk70].sizeX = 0xFA;
        D_800EC410.roomObjs[arg0->unk70].sizeZ = 0xFA;
        arg0->anim = 0;
        arg0->animFrame = *arg0->animTable;
        arg0->flags.w |= 8;
    }
    func_8013D3B8(arg0);
    func_8013D000(arg0);
    Zako_FollowPath_800585F0(arg0, func_8013D0B0(arg0, 0x14, 8), 0, 0);
    Obj_ApplyVelocity_80055510(arg0);
    func_8013D294(arg0);
    func_8013D430(arg0);
}
