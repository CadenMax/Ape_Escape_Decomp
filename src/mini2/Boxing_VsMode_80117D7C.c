#include "ctx.h"

typedef struct {
    u8 pad0[0x3A2];
    u16 unk3A2;
    u8 pad3A4[0x484];
} Ent;

extern s16 D_800BCF1E;
extern s16 D_800BCF1C;
extern s16 D_800BCF44;
extern s16 D_800BCF48;
extern Ent D_80146380[2];
extern void Boxing_LoadHeads_80110464(void);
extern s16 Boxing_SelectBoxer_8010CE00(s32, s32, s32);
extern s16 Boxing_RunGame_80116FCC(s32);
extern void Boxing_PlaySE_80112038(s32);

void Boxing_VsMode_80117D7C(void) {
    s16 r;

    D_800BCF1E = -1;
    D_800BCF1C = -1;
    Boxing_LoadHeads_80110464();
    r = Boxing_SelectBoxer_8010CE00(D_800BCF44, 0, 9);
    if (r >= 0) {
        D_800BCF44 = r;
    }
    D_80146380[0].unk3A2 = D_800BCF44;
    r = Boxing_SelectBoxer_8010CE00(D_800BCF48, 1, 0xA);
    if (r >= 0) {
        D_800BCF48 = r;
    }
    D_80146380[1].unk3A2 = D_800BCF48;
    while (Boxing_RunGame_80116FCC(0x1000) == -2) {
        Boxing_PlaySE_80112038(3);
    }
}
