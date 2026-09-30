#include "ctx.h"

typedef struct {
    u8 pad0[0x3A2];
    u16 unk3A2;
    u8 pad3A4[0x484];
} Ent;

extern s16 D_800BCF1E_loadedModelP2;
extern s16 D_800BCF1C_loadedModel;
extern s16 D_800BCF44_player1Boxer;
extern s16 D_800BCF48_player2Boxer;
extern Ent D_80146380_boxers[2];
extern void Boxing_LoadHeads_80110464(void);
extern s16 Boxing_SelectBoxer_8010CE00(s32, s32, s32);
extern s16 Boxing_RunGame_80116FCC(s32);
extern void Boxing_PlaySE_80112038(s32);

void Boxing_VsMode_80117D7C(void) {
    s16 r;

    D_800BCF1E_loadedModelP2 = -1;
    D_800BCF1C_loadedModel = -1;
    Boxing_LoadHeads_80110464();
    r = Boxing_SelectBoxer_8010CE00(D_800BCF44_player1Boxer, 0, 9);
    if (r >= 0) {
        D_800BCF44_player1Boxer = r;
    }
    D_80146380_boxers[0].unk3A2 = D_800BCF44_player1Boxer;
    r = Boxing_SelectBoxer_8010CE00(D_800BCF48_player2Boxer, 1, 0xA);
    if (r >= 0) {
        D_800BCF48_player2Boxer = r;
    }
    D_80146380_boxers[1].unk3A2 = D_800BCF48_player2Boxer;
    while (Boxing_RunGame_80116FCC(0x1000) == -2) {
        Boxing_PlaySE_80112038(3);
    }
}
