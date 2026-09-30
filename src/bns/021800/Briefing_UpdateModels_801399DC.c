#include "ctx.h"
#include "game.h"

typedef struct Pair {
    u16 unk0;
    s16 unk2;
} Pair;

typedef struct Model {
    u8 pad0[6];
    u16 unk6;
} Model;

typedef struct Item {
    Model *unk0;
    u8 pad4[0x10];
    s32 unk14;
    u8 pad18[0xC];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 pad30[0x2C];
    u16 unk5C;
    u16 unk5E;
    s16 unk60;
    s16 unk62;
    s16 unk64;
    u8 pad66[0xA];
    s16 unk70;
    u16 unk72;
    Pair *unk74;
    s16 unk78;
    s16 unk7A;
    s16 unk7C;
    s16 unk7E;
    s16 unk80;
    s16 unk82;
    s16 unk84;
    s16 unk86;
} Item;

typedef struct Ctl {
    u8 pad0[0x20];
    void *unk20;
    u8 pad24[0x48 - 0x24];
    s32 unk48;
} Ctl;

extern Ctl D_8013B9D8_textCursor;
extern u8 D_8013B090_script[];
extern s32 D_800EA120;
extern s32 D_800E9D40;
extern u8 *D_800B4E24_roomModels;
extern s32 func_8002FB70(s32);
extern void Briefing_ClampVertsY_80139F18(s32, s32, s32);
extern void Model_DrawWireframe_8001C938(void *, s32 *, Item *);
extern void Briefing_CopySplitRow_80139E44(s32);
extern void RoomModel_Project_8001610C(void *, s32 *, s32 *);
extern void RoomModel_Draw_80017F1C(void *, s32 *, void *, s32);

extern Game D_800EC410_game;
extern s32 D_800E7DC0_projVerts;

extern void func_80030200(s16 *, void *);
extern void Matrix_FromDirXZ_80014824(void *, s32);
extern void Model_PoseBones_800157A0(Item *, s32);
extern void Model_ProjectVerts_80016A80(Item *);
extern void Model_Draw_80017CF4(void *, s32 *, Item *);

void Briefing_UpdateModels_801399DC(Item *arr) {
    u8 m[8];
    s32 i;
    s32 dx, dy, dz;
    s32 n;
    s32 m1;
    Pair *tbl;
    Item *p;
    s32 k;

    for (i = 0; i < 5; i++) {
        p = &arr[i];
        if (!(p->unk72 & 1)) {
            continue;
        }
        if ((m1 = p->unk7E) > 0) {
            dx = (p->unk78 - p->unk60) / m1;
            dy = (p->unk7A - p->unk62) / m1;
            dz = (p->unk7C - p->unk64) / m1;
            p->unk7E = --m1;
            p->unk60 += dx;
            p->unk62 += dy;
            p->unk64 += dz;
        }
        if ((n = p->unk86) > 0) {
            p->unk24 += (p->unk80 - p->unk24) / n;
            p->unk28 += (p->unk82 - p->unk28) / n;
            p->unk2C += (p->unk84 - p->unk2C) / n;
            p->unk86 = --n;
        }
        func_80030200(&p->unk60, m);
        Matrix_FromDirXZ_80014824(m, p->unk14);
        p->unk5C++;
        tbl = p->unk74;
        if (tbl[p->unk5E].unk2 < p->unk5C) {
            if (p->unk70 != -1) {
                p->unk5C = tbl[p->unk70].unk0;
                p->unk5E = p->unk70;
            } else {
                p->unk5C--;
            }
        }
        Model_PoseBones_800157A0(p, 1);
        Model_ProjectVerts_80016A80(p);
        if (p->unk72 & 2) {
            if (D_800EC410_game.gameMode == 0x17) {
                continue;
            }
            if (D_8013B9D8_textCursor.unk20 == D_8013B090_script) {
                k = func_8002FB70(D_800EC410_game.frame << 4) / 80 + 0x96;
            } else {
                k = func_8002FB70(D_800EC410_game.frame << 4) / 50 + 0x8C;
            }
            Briefing_ClampVertsY_80139F18(1, p->unk0->unk6, k);
            Model_Draw_80017CF4(D_800EC410_game.ot, &D_800EA120, p);
            Briefing_ClampVertsY_80139F18(0, p->unk0->unk6, k);
            Model_DrawWireframe_8001C938(D_800EC410_game.ot, &D_800EA120, p);
            Briefing_CopySplitRow_80139E44(k);
        } else {
            Model_Draw_80017CF4(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, &D_800E7DC0_projVerts, p);
            if (D_8013B9D8_textCursor.unk48 != 0) {
                RoomModel_Project_8001610C(D_800B4E24_roomModels + 0x80, &D_800E9D40, &D_800E7DC0_projVerts);
                RoomModel_Draw_80017F1C(D_800EC410_game.ot, &D_800E7DC0_projVerts, D_800B4E24_roomModels + 0x80, 0);
            }
        }
    }
}
