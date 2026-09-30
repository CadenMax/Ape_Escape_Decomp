#include "ctx.h"
#include "zako.h"

typedef struct AnimFrame {
    u16 unk0;
    u16 unk2;
} AnimFrame;

extern void Zako_WarpToPathPoint_80058658(Zako *, s32);
extern void Zako_FacePathPoint_8005868C(Zako *, s32);
extern void func_80058154(Zako *, s32);
extern void Zako_SpawnType_80056BE4(s32, s32 *, s32);
extern void Zako_SetStateAnim_80056E70(Zako *, s32, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);

// ZAKO type 0x55: follows its patrol path start; a monkey signal (unkCF 1) makes it release a type 0x6F (SE 0x77), signal 3 plays anim 3.
void ZakoAI_Type55_Update_8013DCE4(Zako *arg0) {
    s32 sp10[3];
    s32 temp;

    if (!((arg0->flags.w >> 3) & 1)) {
        arg0->attack = 0;
        arg0->collFlags = -0x3EFF;
        arg0->shadowSize = 0;
        if (arg0->pathLen != 0) {
            Zako_WarpToPathPoint_80058658(arg0, 0);
            Zako_FacePathPoint_8005868C(arg0, 1);
        }
        arg0->anim = 2;
        arg0->animFrame = ((AnimFrame *)arg0->animTable)[2].unk0;
        arg0->flags.w |= 8;
    }
    func_80058154(arg0, arg0->radius);

    switch (arg0->monkeySignal) {
    case 1:
        if (arg0->state == 1) {
            sp10[0] = arg0->posX + ((arg0->dir.vx * 25) >> 9);
            sp10[1] = arg0->posY - 0x190;
            sp10[2] = arg0->posZ + ((arg0->dir.vz * 25) >> 9);
            Zako_SpawnType_80056BE4(0x6F, sp10, arg0->slot);
        }
        Zako_SetStateAnim_80056E70(arg0, 2, 4);
        Obj_PlaySE_80055424(arg0, 0x77);
        break;
    case 3:
        if (arg0->state != 1) {
            Zako_SetStateAnim_80056E70(arg0, 2, 3);
        }
        break;
    }

    arg0->monkeySignal = 0;
    if (arg0->state == 2) {
        temp = arg0->anim;
        if (arg0->animFrame >= ((AnimFrame *)arg0->animTable)[temp].unk2) {
            switch (temp) {
            case 1:
            case 3:
                arg0->state = 1;
                arg0->anim = 2;
                arg0->animFrame = ((AnimFrame *)arg0->animTable)[2].unk0;
                break;
            case 4:
                arg0->anim = 1;
                arg0->animFrame = ((AnimFrame *)arg0->animTable)[1].unk0;
                break;
            }
        }
    }
}
