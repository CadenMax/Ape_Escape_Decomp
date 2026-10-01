#include "ctx.h"
#include "zako.h"

typedef struct Unk60 {
    u8 b[8];
} Unk60;

typedef struct Unk80144F38 {
    char pad0[0x24];
    s32 posX;                           // 0x24 position (object header posX)
    s32 posY;                           // 0x28 posY
    s32 posZ;                           // 0x2C posZ
    char pad30[0x5C - 0x30];
    s16 animFrame;                      // 0x5C animFrame
    char pad5E[2];
    Unk60 dir;                          // 0x60 facing, copied from the zako's dir
    char pad68[0x70 - 0x68];
    s16 velX;                           // velocity x, added to posX per frame (halved on each bounce)
    s16 velY;                           // velocity y: +4 per frame (gravity), negated / 3 on a bounce
    s16 velZ;                           // velocity z
    s16 bounces;                        // ground hits so far; the piece stops at 2
} Unk80144F38;

extern s32 D_8014495C_pieceAngles[];
extern Unk80144F38 D_80144F38_type3CPieces[];
extern u16 D_800AE9D0_rand1;

extern void Zako_LoadModel_80052058(Unk80144F38 *, s32);
extern void Zako_LoadAnims_800520C8(Unk80144F38 *, s32);
extern s32 func_8002FC40(s32);
extern s32 func_8002FB70(s32);

void ZakoAI_Type3C_InitPieces_8013DD64(Zako *z) {
    s32 i;
    s32 id;
    Unk80144F38 *p;

    for (i = 0; i < 7; i++) {
        p = &D_80144F38_type3CPieces[i];
        id = i + 0x79;
        Zako_LoadModel_80052058(p, id);
        Zako_LoadAnims_800520C8(p, id);
        p->animFrame = 0;
        p->dir = *(Unk60 *)&z->dir;
        p->posX = z->posX;
        p->posY = z->posY;
        p->posZ = z->posZ;
        if (id == 0x7B) {
            p->velX = 0;
            p->velZ = 0;
        } else {
            p->velX = (func_8002FC40(D_8014495C_pieceAngles[i]) * (((s32)((u16)(D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) - 0x80) / 2)) >> 12;
            p->velZ = (func_8002FB70(D_8014495C_pieceAngles[i]) * (((s32)((u16)(D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) - 0x80) / 2)) >> 12;
        }
        p->bounces = 0;
        p->velY = -(s32)((u16)(D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) / 6 - 0x10;
    }
}
