#include "ctx.h"
#include "zako.h"

typedef struct AnimFrame {
    u16 unk0;
    u16 unk2;
} AnimFrame;

extern s16 func_8002FC40(s16);
extern s16 func_8002FB70(s16);
extern void ZakoAI_Type60_InitDebris_8013F380(void);
extern void func_80058154(Zako *, s16);
extern s32 Player_WithinXZ_80057114(s32, s32, s32);
extern void Zako_SpawnType_80056BE4(s32, s32, s32);
extern void ZakoAI_Type60_CheckHit_8013F818(Zako *);

// ZAKO type 0x60 (level 27): 6-life container that opens when Spike is within 0x600 and releases a type 0x18; only a Spike contact whose shape is not 0xD00 breaks it, into 16 model-0xB5 pieces.
void ZakoAI_Type60_Update_8013F894(Zako *arg0) {
    s32 state;
    s32 angle;

    if (((arg0->flags.w >> 3) & 1) == 0) {
        arg0->shadowSize = 0x32;
        arg0->turnSpeed = 0x5B;
        arg0->size = 5;
        arg0->radius = 0x50;
        arg0->viewRadius = 0xE6;
        arg0->life = 6;
        arg0->weight = 9;
        arg0->drops = 1;
        arg0->flags.w &= ~1;
        angle = arg0->heading + 0x800;
        arg0->flags.w &= ~0x1000;
        arg0->heading = angle % 0x1000;
        arg0->dir.vx = func_8002FC40(arg0->heading);
        arg0->dir.vz = func_8002FB70(arg0->heading);
        ZakoAI_Type60_InitDebris_8013F380();
        arg0->anim = 0;
        arg0->animFrame = ((AnimFrame *)arg0->animTable)[0].unk0;
        arg0->flags.w |= 8;
    }
    func_80058154(arg0, arg0->radius);
    state = arg0->state;
    switch (state) {
    case 1:
        if (Player_WithinXZ_80057114(arg0->posX, arg0->posZ, 0x600) != 0) {
            arg0->state = 2;
            arg0->anim = state;
            arg0->animFrame = ((AnimFrame *)arg0->animTable)[1].unk0;
        }
        break;
    case 2:
        if (arg0->animFrame >= ((AnimFrame *)arg0->animTable)[arg0->anim].unk2) {
            arg0->state = 3;
            arg0->anim = 0;
            arg0->animFrame = ((AnimFrame *)arg0->animTable)[0].unk0;
            Zako_SpawnType_80056BE4(0x18, 0, arg0->slot);
            arg0->flags.w &= ~1;
        }
        break;
    case 3:
        if (arg0->flags.w & 1) {
            arg0->state = 1;
        }
        break;
    }
    ZakoAI_Type60_CheckHit_8013F818(arg0);
}
