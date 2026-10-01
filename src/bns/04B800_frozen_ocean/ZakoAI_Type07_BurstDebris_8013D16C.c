#include "ctx.h"
#include "zakoshots.h"
#include "zako.h"

typedef struct Deb {
    u8 pad0[0x24];
    s32 x;
    s32 y;
    s32 z;
    u8 pad30[0x2C];
    s16 unk5C;
    u8 pad5E[2];
    s16 unk60;
    s16 unk62;
    s16 unk64;
    s16 unk66;
    u8 pad68[8];
    s16 unk70;
    s16 unk72;
    s16 unk74;
    s16 unk76;
    s16 unk78;
    s16 unk7A;
    s16 unk7C;
    s16 unk7E;
    s16 unk80;
    u8 unk82;
    u8 unk83;
} Deb;

extern ZakoType07Collider D_80140B80_type07BackCollider;
extern void Zako_AddFrameHook_800575A8(void *);
extern void ZakoAI_Type07_UpdateDebris_8013D488();

extern Deb D_80140BC8_type07Debris[16];
extern u16 D_800AE9D0_rand1;
extern u16 D_800AE9D2_rand2;
extern s32 Zako_LoadModel_80052058(Deb *, s32);
extern void Zako_LoadAnims_800520C8(Deb *, s32);

#define RAND0() (t = D_800AE9D0_rand1 * 5 + 1, D_800AE9D0_rand1 = t, t >> 8)
#define RAND1() (t = D_800AE9D2_rand2 * 5 + 1, D_800AE9D2_rand2 = t, t >> 8)
void ZakoAI_Type07_BurstDebris_8013D16C(Zako *obj) {
    Deb *p;
    s32 i;
    u16 t;
    ZakoType07Collider *v;

    for (i = 0; i < 16; i++) {
        p = &D_80140BC8_type07Debris[i];
        Zako_LoadModel_80052058(p, (i & 1) + 0xA1);
        Zako_LoadAnims_800520C8(p, (i & 1) + 0xA1);
        v = &D_80140B80_type07BackCollider;
        p->unk64 = 0x1000;
        p->unk5C = 0;
        p->unk62 = 0;
        p->unk60 = 0;
        p->unk66 = 3;
        p->x = v->x + RAND1() - 0x80;
        p->y = v->y - RAND1();
        p->z = v->z + RAND1() - 0x80;
        p->unk70 = (RAND0() - 0x80) / 4;
        p->unk74 = (RAND0() - 0x80) / 4;
        p->unk72 = -RAND0() / 4 - 0x40;
        p->unk76 = ((u16)(RAND0() % 20U) << 12) / 360;
        p->unk78 = ((u16)(RAND0() % 20U) << 12) / 360;
        p->unk7A = ((u16)(RAND0() % 20U) << 12) / 360;
        p->unk80 = 0;
        p->unk7E = 0;
        p->unk7C = 0;
        p->unk83 = 0x3C;
        p->unk82 = obj->slot;
    }
    Zako_AddFrameHook_800575A8(ZakoAI_Type07_UpdateDebris_8013D488);
}
