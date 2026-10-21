#include "ctx.h"
#include "zako.h"

typedef struct Entry {
    u16 start;                          // Zako.animTable entry: first frame
    u16 end;                            // Zako.animTable entry: last frame
} Entry;

typedef struct Player {
    char pad0[0x24]; // 0x00
    u16 unk24; // 0x24
    u16 unk26; // 0x26
    u16 unk28; // 0x28
    u16 unk2A; // 0x2A
    u16 unk2C; // 0x2C
} Player;

extern u16 D_800AE9D0_rand1;
#define RND() (D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1)

extern void Zako_EmptyStub_80058154(Zako *, s16);
extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern void ZakoAI_Type38_UpdateHeight_8013D474(Zako *);
extern s32 Player_WithinXZ_80057114(s32, s32, s32);
extern void ZakoAI_Type38_Hop_8013D2D0(Zako *);
extern void ZakoAI_Type38_Flee_8013D430(Zako *);
extern void ZakoAI_Type38_LandEffect_8013D144(Zako *);
extern void ZakoAI_Type38_CheckHit_8013D4B4(Zako *);

void ZakoAI_Type38_Update_8013D51C(Zako *z) {
    if (((z->flags.w >> 3) & 1) == 0) {
        z->turnSpeed = 0x5B;
        z->shadowSize = 0x64;
        z->radius = 0x64;
        z->collFlags = -0x4000;
        z->life = 0xC;
        z->weight = 7;
        z->size = 6;
        z->drops = 1;
        z->unkDD = 1;
        z->anim = 0;
        z->unkA8 = 0;
        z->flags.w &= ~0x1000;
        z->animFrame = ((Entry *)z->animTable)[0].start;
        Obj_Countdown_800558AC(z, RND() >> 9);
        z->flags.w |= 8;
    }

    ZakoAI_Type38_UpdateHeight_8013D474(z);
    Zako_EmptyStub_80058154(z, z->radius);

    if ((z->flags.w >> 20) & 1) {
        z->flags.w &= ~0x100000;
        z->state = 3;
    }

    switch (z->state) {
    case 1:
        if (Player_WithinXZ_80057114(z->homeX, z->homeZ, z->searchRadius) != 0) {
            z->state = 2;
            z->anim = 2;
            z->animFrame = ((Entry *)z->animTable)[2].start;
        }

        if (Obj_Countdown_800558AC(z, -1) == 0 && z->animFrame >= ((Entry *)z->animTable)[z->anim].end) {
            if (z->anim == 0) {
                z->anim = 1;
                z->animFrame = ((Entry *)z->animTable)[1].start;
            } else {
                z->anim = 0;
                z->animFrame = ((Entry *)z->animTable)[0].start;
                Obj_Countdown_800558AC(z, (RND() >> 9) + 10);
            }
        }
        break;
    case 2:
        if (z->animFrame >= ((Entry *)z->animTable)[z->anim].end) {
            z->state = 3;
            z->anim = 3;
            z->animFrame = ((Entry *)z->animTable)[3].start;
        }
        break;
    case 3:
        ZakoAI_Type38_Hop_8013D2D0(z);
        break;
    case 4:
        ZakoAI_Type38_Flee_8013D430(z);

        if (Obj_Countdown_800558AC(z, -1) == 0) {
            z->state = 3;
        }
        break;
    case 5:
        if (z->animFrame >= ((Entry *)z->animTable)[z->anim].end) {
            z->state = 1;
            z->anim = 0;
            z->animFrame = ((Entry *)z->animTable)[0].start;
            Obj_Countdown_800558AC(z, RND() >> 9);
        }
        break;
    }

    ZakoAI_Type38_LandEffect_8013D144(z);
    ZakoAI_Type38_CheckHit_8013D4B4(z);
}
