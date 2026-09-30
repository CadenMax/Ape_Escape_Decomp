#include "ctx.h"

typedef struct Unk80059A74Sub {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    s16 unk26;
} Unk80059A74Sub;

typedef struct Unk80059A74 {
    Unk80059A74Sub *unk0;
    void *unk4;
    s8 pad8[0x14];
    s16 unk1C;
    s16 unk1E;
    s16 unk20;
} Unk80059A74;

extern Unk80059A74Sub *Collision_AllocShape_80072280(void);
extern void Collision_Set_80071EA4(s32, void *, void *);

void Weapon_AddHitSphere_80059A74(Unk80059A74 *arg0, s16 arg1, s16 arg2, s16 arg3) {
    Unk80059A74Sub *p;

    p = Collision_AllocShape_80072280();
    arg0->unk0 = p;
    if (p != 0) {
        p->unk0 = arg0->unk1C;
        arg0->unk0->unk4 = arg0->unk1E - 0x40;
        arg0->unk0->unk8 = arg0->unk20;
        arg0->unk0->unk20 = arg1;
        arg0->unk0->unk24 = arg2;
        arg0->unk0->unk26 = arg3;
        Collision_Set_80071EA4(6, arg0->unk0, arg0->unk4);
    }
}
