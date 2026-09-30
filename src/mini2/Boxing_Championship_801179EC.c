#include "ctx.h"

typedef struct {
    u16 id;
    u16 win;
    u16 lose;
    u16 unk6;
} Rec;

typedef struct {
    u8 pad0[0x3A2];
    s16 unk3A2;
    u8 pad3A4[0x826];
    u16 unkBCA;
} Obj;

extern s16 D_800BCF1C_loadedModel;
extern s16 D_800BCF1E_loadedModelP2;
extern s16 D_800BCF44_player1Boxer;
extern s16 D_800BCF2E_championKOs;
extern s16 D_800BCF42_ladderPlace;
extern s16 D_800BCF26_cpuStrength;
extern s16 D_800BCE84_matchResult;
extern s16 D_800BCE14_rosterCount;
extern u16 D_800BCF1A_round;
extern u16 D_800BCF18_clockSeconds;
extern u32 D_800BCE00_options;
extern Obj D_80146380_boxers;
extern Rec D_80147770_ladder[];
extern u16 D_8012EDF8_strengthTable[];
extern s16 D_80135E78_roster[];
extern s16 D_80135E50_bestKoTimes[];

extern void Boxing_LoadHeads_80110464(void);
extern s16 Boxing_SelectBoxer_8010CE00(s32, s32, s32);
extern void Boxing_BuildLadder_80117648(s32);
extern void Boxing_LadderScreen_8010EFBC(s32);
extern s16 Boxing_RunGame_80116FCC(s32);
extern void func_801209D8(s32);
extern void Boxing_ClearScreen_801119F4(void);
extern void Boxing_ChampionEnding_801164FC(s32);

s16 Boxing_Championship_801179EC(void) {
    Rec *rec;
    Rec tmp;
    s16 r;
    s16 n;
    s16 j;
    u16 id;
    s16 t;

    D_800BCF1C_loadedModel = D_800BCF1E_loadedModelP2 = -1;
    Boxing_LoadHeads_80110464();
    t = Boxing_SelectBoxer_8010CE00(D_800BCF44_player1Boxer, 0, 7);
    if (t >= 0) {
        D_800BCF44_player1Boxer = t;
    }
    D_80146380_boxers.unk3A2 = D_800BCF44_player1Boxer;
    Boxing_BuildLadder_80117648(D_800BCF44_player1Boxer);
    D_800BCF2E_championKOs = 0;
    D_800BCF42_ladderPlace = 5;
    Boxing_LadderScreen_8010EFBC(5);
    for (;;) {
        n = D_800BCF42_ladderPlace;
        { s32 m = n - 1; rec = &D_80147770_ladder[m]; }
        D_80146380_boxers.unkBCA = rec->id;
        if (n >= 2) {
            D_800BCF26_cpuStrength = D_8012EDF8_strengthTable[(s16)rec->id];
        } else {
            D_800BCF26_cpuStrength = 7;
        }
        r = Boxing_RunGame_80116FCC(0);
        if (r != 0) {
            break;
        }
        n = D_800BCF42_ladderPlace;
        D_80147770_ladder[n].unk6 = D_800BCF2E_championKOs;
        switch (D_800BCE84_matchResult) {
        case 0:
            D_80147770_ladder[n].win++;
            D_80147770_ladder[n - 1].lose++;
            break;
        case 1:
            D_80147770_ladder[n].lose++;
            D_80147770_ladder[n - 1].win++;
            break;
        }
        if (D_800BCE84_matchResult != 0) {
            break;
        }
        r = D_80146380_boxers.unkBCA;
        if ((u16)r < 0x14) {
            for (j = 0; j < D_800BCE14_rosterCount; j++) {
                if (D_80135E78_roster[j] == r) {
                    break;
                }
            }

            if (j == D_800BCE14_rosterCount) {
                { s16 *tb = D_80135E78_roster; tb[j] = r; }
                D_80135E50_bestKoTimes[j] = 0x400;
                D_800BCE14_rosterCount++;
            }
            t = D_800BCF18_clockSeconds + (D_800BCF1A_round << 8);
            if (t < D_80135E50_bestKoTimes[j]) {
                D_80135E50_bestKoTimes[j] = t;
            }
        }
        tmp = D_80147770_ladder[D_800BCF42_ladderPlace - 1];
        D_80147770_ladder[D_800BCF42_ladderPlace - 1] = D_80147770_ladder[D_800BCF42_ladderPlace];
        D_80147770_ladder[D_800BCF42_ladderPlace] = tmp;
        if (--D_800BCF42_ladderPlace == 0) {
            D_800BCE00_options |= 0x40000;
            func_801209D8(0);
            Boxing_ClearScreen_801119F4();
            func_801209D8(0x1E);
            Boxing_ChampionEnding_801164FC(D_800BCF2E_championKOs);
            r = 0;
            break;
        }
        Boxing_LadderScreen_8010EFBC(D_800BCF42_ladderPlace);
    }
    return r;
}
