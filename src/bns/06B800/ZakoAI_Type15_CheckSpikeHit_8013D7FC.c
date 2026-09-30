#include "ctx.h"
#include "zako.h"

typedef struct Unk142CA0 {
    u8 pad0[0x2C];
    u32 unk2C;
} Unk142CA0;

extern Unk142CA0 D_80142CA0_type15BodyShape;
extern u32 D_80142CD8_type15Target;

extern void Collision_Remove_80072078(Unk142CA0 *);
extern void Target_Remove_8007CE24(u32 *);
extern void Sound_PlaySE_800878D0(s32);
extern void Sound_FreeLoopSlot_800881F8(s32);

void ZakoAI_Type15_CheckSpikeHit_8013D7FC(Zako *arg0) {
    if ((D_80142CA0_type15BodyShape.unk2C >> 0x1C) == 0xB) {
        Collision_Remove_80072078(&D_80142CA0_type15BodyShape);
        Target_Remove_8007CE24(&D_80142CD8_type15Target);
        arg0->state = 2;
        arg0->anim = 1;
        arg0->animFrame = arg0->animTable[2];
        Sound_PlaySE_800878D0(0xAC);
        Sound_PlaySE_800878D0(0xAD);
        Sound_FreeLoopSlot_800881F8(arg0->loopSE);
    }
}
