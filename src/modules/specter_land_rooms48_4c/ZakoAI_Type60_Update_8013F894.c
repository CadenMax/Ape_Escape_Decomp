#include "ctx.h"
#include "zako.h"

typedef struct AnimFrame {
    u16 start;                          // animTable entry: first frame
    u16 end;                            // animTable entry: last frame
} AnimFrame;

extern s16 rcos(s16);
extern s16 rsin(s16);
extern void ZakoAI_Type60_InitDebris_8013F380(void);
extern void Zako_EmptyStub_80058154(Zako *, s16);
extern s32 Player_WithinXZ_80057114(s32, s32, s32);
extern void Zako_SpawnType_80056BE4(s32, s32, s32);
extern void ZakoAI_Type60_CheckHit_8013F818(Zako *);

// ZAKO type 0x60 (level 27): when Spike is within 0x600 (xz) it plays anim 1 and at its end spawns a type 0x18, then waits until the 0x18 re-arms it (flag bit 0). It is set up with life 6, but any attack-shape contact (kind 0xB) whose shape's unk24 & 0xFF00 is not 0xD00 sets life 0 and breaks it into 16 model-0xB5 pieces (SE 0x15, 0x69).
void ZakoAI_Type60_Update_8013F894(Zako *z) {
    s32 state;
    s32 angle;

    if (((z->flags.w >> 3) & 1) == 0) {
        z->shadowSize = 0x32;
        z->turnSpeed = 0x5B;
        z->size = 5;
        z->radius = 0x50;
        z->height = 0xE6;
        z->life = 6;
        z->weight = 9;
        z->drops = 1;
        z->flags.w &= ~1;
        angle = z->heading + 0x800;
        z->flags.w &= ~0x1000;
        z->heading = angle % 0x1000;
        z->dir.vx = rcos(z->heading);
        z->dir.vz = rsin(z->heading);
        ZakoAI_Type60_InitDebris_8013F380();
        z->anim = 0;
        z->animFrame = ((AnimFrame *)z->animTable)[0].start;
        z->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(z, z->radius);
    state = z->state;
    switch (state) {
    case 1:
        if (Player_WithinXZ_80057114(z->posX, z->posZ, 0x600) != 0) {
            z->state = 2;
            z->anim = state;
            z->animFrame = ((AnimFrame *)z->animTable)[1].start;
        }
        break;
    case 2:
        if (z->animFrame >= ((AnimFrame *)z->animTable)[z->anim].end) {
            z->state = 3;
            z->anim = 0;
            z->animFrame = ((AnimFrame *)z->animTable)[0].start;
            Zako_SpawnType_80056BE4(0x18, 0, z->slot);
            z->flags.w &= ~1;
        }
        break;
    case 3:
        if (z->flags.w & 1) {
            z->state = 1;
        }
        break;
    }

    ZakoAI_Type60_CheckHit_8013F818(z);
}
