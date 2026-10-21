#include "ctx.h"
#include "zako.h"

typedef struct Frame {
    u16 start;                          // animTable entry start frame
    u16 end;                            // animTable entry end frame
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

// A large collision box (radius 700, height 1436) with a slingshot target. A hit (contact kind 0xB on the box) opens it; after the opening anim it stays open for 240 frames and then closes once Spike is not within 0x600 (x/z). Loop SE 0x70B5 plays while it is closed.
void ZakoAI_Type15_Update_8013D884(Zako *z) {
    u16 frame;

    if (!((z->flags.w >> 3) & 1)) {
        z->radius = 1;
        z->height = -0x64;
        z->size = 0x19;
        z->shadowSize = 0;
        z->flags.w = (z->flags.w & ~0x1000) | 0x200;
        Zako_WarpToPathPoint_80058658(z, 0);
        Zako_FacePathPoint_8005868C(z, 1);
        ZakoAI_Type15_AddBodyBox_8013D72C(z);
        z->loopSE = Sound_AddLoopEntry_8008850C(0x70B5, 0x1F40, D_80142CA0_type15BodyShape);
        z->anim = 0;
        z->animFrame = ((Frame *)z->animTable)->start;
        z->flags.w |= 8;
    }

    switch (z->state) {
    case 1:
        ZakoAI_Type15_CheckSpikeHit_8013D7FC(z);
        break;
    case 2:
        if (z->animFrame >= ((Frame *)z->animTable)[z->anim].end) {
            z->state = 3;
            z->anim = 2;
            z->animFrame = ((Frame *)z->animTable)[2].start;
            Obj_Countdown_800558AC(z, 0xF0);
        }
        break;
    case 3:
        if (Obj_Countdown_800558AC(z, -1) == 0) {
            if (Player_WithinXZ_80057114(D_80142CA0_type15BodyShape[0], D_80142CA0_type15BodyShape[2], 0x600) == 0) {
                z->state = 4;
                z->anim = 1;
                z->animFrame = ((Frame *)z->animTable)[1].end - 2;
                ZakoAI_Type15_AddBodyBox_8013D72C(z);
                Sound_PlaySE_800878D0(0xAD);
            }
        }
        break;
    case 4:
        frame = z->animFrame - 2;
        z->animFrame = frame;

        if (((Frame *)z->animTable)[z->anim].start >= frame) {
            z->state = 1;
            z->anim = 0;
            z->animFrame = ((Frame *)z->animTable)[0].start;
            z->loopSE = Sound_AddLoopEntry_8008850C(0x70B5, 0x1F40, D_80142CA0_type15BodyShape);
        }
        break;
    }
}
