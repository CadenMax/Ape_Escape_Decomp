#include "ctx.h"
#include "game.h"

typedef struct Entity {
    u8 unk00[0x14];
    s32 unk14;
    u8 unk18[0xC];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 unk30[0x40];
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
} Entity;

extern Entity D_801438B0_type71Debris[16];
extern Game D_800EC410_game;
extern s32 D_800E7DC0_projVerts;

extern s32 Obj_IsOffscreen_80051430(void *, s32, s32);
extern void func_80030FC0(void *, s32);
extern void Model_PoseBones_800157A0(void *, s32);
extern void Model_ProjectVerts_80016A80(void *);
extern void Model_DrawEnvOrLit_80016EDC(void *, void *, void *);

void ZakoAI_Type71_UpdateDebris_8013FAB8(void) {
    s32 i;
    Entity *base;
    Entity *p;

    base = D_801438B0_type71Debris;
    for (i = 0; i < 16; i++) {
        p = base + i;
        if (p->unk83 != 0) {
            p->unk83--;
            p->unk24 += p->unk70;
            p->unk28 += p->unk72;
            p->unk2C += p->unk74;
            p->unk72 += 7;
            if (p->unk28 >= -0xA00) {
                p->unk28 = -0xA00;
                p->unk72 = -(p->unk72 / 2);
            }
            p->unk7C = (p->unk7C + p->unk76) % 0x1000;
            p->unk7E = (p->unk7E + p->unk78) % 0x1000;
            p->unk80 = (p->unk80 + p->unk7A) % 0x1000;
            if (Obj_IsOffscreen_80051430(&p->unk24, 0, 0) == 0) {
                func_80030FC0(&p->unk7C, p->unk14);
                Model_PoseBones_800157A0(p, 3);
                Model_ProjectVerts_80016A80(p);
                Model_DrawEnvOrLit_80016EDC(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, &D_800E7DC0_projVerts, p);
            }
        }
    }
}
