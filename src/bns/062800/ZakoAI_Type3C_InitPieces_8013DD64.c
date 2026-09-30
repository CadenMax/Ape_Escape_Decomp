#include "ctx.h"
#include "zako.h"

typedef struct Unk60 {
    u8 b[8];
} Unk60;

typedef struct Unk80144F38 {
    char pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    char pad30[0x5C - 0x30];
    s16 unk5C;
    char pad5E[2];
    Unk60 unk60;
    char pad68[0x70 - 0x68];
    s16 unk70;
    s16 unk72;
    s16 unk74;
    s16 unk76;
} Unk80144F38;

extern s32 D_8014495C_pieceAngles[];
extern Unk80144F38 D_80144F38_type3CPieces[];
extern u16 D_800AE9D0_rand1;

extern void Zako_LoadModel_80052058(Unk80144F38 *, s32);
extern void Zako_LoadAnims_800520C8(Unk80144F38 *, s32);
extern s32 func_8002FC40(s32);
extern s32 func_8002FB70(s32);

void ZakoAI_Type3C_InitPieces_8013DD64(Zako *arg0) {
    s32 i;
    s32 id;
    Unk80144F38 *p;

    for (i = 0; i < 7; i++) {
        p = &D_80144F38_type3CPieces[i];
        id = i + 0x79;
        Zako_LoadModel_80052058(p, id);
        Zako_LoadAnims_800520C8(p, id);
        p->unk5C = 0;
        p->unk60 = *(Unk60 *)&arg0->dir;
        p->unk24 = arg0->posX;
        p->unk28 = arg0->posY;
        p->unk2C = arg0->posZ;
        if (id == 0x7B) {
            p->unk70 = 0;
            p->unk74 = 0;
        } else {
            p->unk70 = (func_8002FC40(D_8014495C_pieceAngles[i]) * (((s32)((u16)(D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) - 0x80) / 2)) >> 12;
            p->unk74 = (func_8002FB70(D_8014495C_pieceAngles[i]) * (((s32)((u16)(D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) - 0x80) / 2)) >> 12;
        }
        p->unk76 = 0;
        p->unk72 = -(s32)((u16)(D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) / 6 - 0x10;
    }
}
