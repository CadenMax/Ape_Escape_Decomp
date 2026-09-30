#include "ctx.h"

typedef struct Particle {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u16 unk8;
    u16 unkA;
    u16 unkC;
    u16 unkE;
    s8 unk10;
    s8 unk11;
    s8 unk12;
    s8 unk13;
} Particle;

extern Particle D_80141418_type1AShots[];

extern void Effect_SpawnSmoke_8006D5A8(Particle *);
extern void ZakoAI_Type20_ShotHitTest_8013DD24(Particle *);

void ZakoAI_Type20_UpdateShots_8013DDD8(void) {
    s32 i;

    for (i = 31; i >= 0; i--) {
        Particle *p = &D_80141418_type1AShots[i];
        if (p->unk10 != 0) {
            p->unk10 = p->unk10 - 1;
            p->unk0 = p->unk0 + p->unk8;
            p->unk2 = p->unk2 + p->unkA;
            p->unk4 = p->unk4 + p->unkC;
            Effect_SpawnSmoke_8006D5A8(p);
            ZakoAI_Type20_ShotHitTest_8013DD24(p);
        }
    }
}
