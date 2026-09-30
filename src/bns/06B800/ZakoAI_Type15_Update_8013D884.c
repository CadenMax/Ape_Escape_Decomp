#include "ctx.h"
#include "zako.h"

typedef struct Frame {
    u16 unk0;
    u16 unk2;
} Frame;

extern u32 D_80142CA0_type15BodyShape[];

extern void Zako_WarpToPathPoint_80058658(Zako *, s32);
extern void Zako_FacePathPoint_8005868C(Zako *, s32);
extern void ZakoAI_Type15_AddBodyBox_8013D72C(Zako *);
extern void ZakoAI_Type15_CheckSpikeHit_8013D7FC(Zako *);
extern u8 Sound_AddLoopEntry_8008850C(s32, s32, void *);
extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern s32 Player_WithinXZ_80057114(u32, u32, s32);
extern void Sound_PlaySE_800878D0(s32);

// A large collision box (radius 700, height 1436) with a slingshot target. A hit from Spike opens it for 240 frames, and it closes again once he is 0x600 away. Loop SE 0x70B5 plays while it is closed.
void ZakoAI_Type15_Update_8013D884(Zako *arg0) {
    u16 temp;

    if (!((arg0->flags.w >> 3) & 1)) {
        arg0->radius = 1;
        arg0->viewRadius = -0x64;
        arg0->size = 0x19;
        arg0->shadowSize = 0;
        arg0->flags.w = (arg0->flags.w & ~0x1000) | 0x200;
        Zako_WarpToPathPoint_80058658(arg0, 0);
        Zako_FacePathPoint_8005868C(arg0, 1);
        ZakoAI_Type15_AddBodyBox_8013D72C(arg0);
        arg0->loopSE = Sound_AddLoopEntry_8008850C(0x70B5, 0x1F40, D_80142CA0_type15BodyShape);
        arg0->anim = 0;
        arg0->animFrame = ((Frame *)arg0->animTable)->unk0;
        arg0->flags.w |= 8;
    }
    switch (arg0->state) {
    case 1:
        ZakoAI_Type15_CheckSpikeHit_8013D7FC(arg0);
        break;
    case 2:
        if (arg0->animFrame >= ((Frame *)arg0->animTable)[arg0->anim].unk2) {
            arg0->state = 3;
            arg0->anim = 2;
            arg0->animFrame = ((Frame *)arg0->animTable)[2].unk0;
            Obj_Countdown_800558AC(arg0, 0xF0);
        }
        break;
    case 3:
        if (Obj_Countdown_800558AC(arg0, -1) == 0) {
            if (Player_WithinXZ_80057114(D_80142CA0_type15BodyShape[0], D_80142CA0_type15BodyShape[2], 0x600) == 0) {
                arg0->state = 4;
                arg0->anim = 1;
                arg0->animFrame = ((Frame *)arg0->animTable)[1].unk2 - 2;
                ZakoAI_Type15_AddBodyBox_8013D72C(arg0);
                Sound_PlaySE_800878D0(0xAD);
            }
        }
        break;
    case 4:
        temp = arg0->animFrame - 2;
        arg0->animFrame = temp;
        if (((Frame *)arg0->animTable)[arg0->anim].unk0 >= temp) {
            arg0->state = 1;
            arg0->anim = 0;
            arg0->animFrame = ((Frame *)arg0->animTable)[0].unk0;
            arg0->loopSE = Sound_AddLoopEntry_8008850C(0x70B5, 0x1F40, D_80142CA0_type15BodyShape);
        }
        break;
    }
}
