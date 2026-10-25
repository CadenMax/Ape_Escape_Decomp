#include "ctx.h"
#include "boxer.h"

typedef struct {
    u16 id;
    u16 win;
    u16 lose;
    u16 kos;                            // KO count
} Rec;

extern s16 D_80135E20_loadedModel;
extern s16 D_80135E22_loadedModelP2;
extern s16 D_80135E48_player1Boxer;
extern s16 D_80135E32_championKOs;
extern s16 D_80135E46_ladderPlace;
extern s16 D_80135E2A_cpuStrength;
extern s16 D_80135D88_matchResult;
extern s16 D_80135D18_rosterCount;
extern u16 D_80135E1E_round;
extern u16 D_80135E1C_clockSeconds;
extern u32 D_80135D04_options;
extern Boxer D_80146380_boxers[];
extern Rec D_80147770_ladder[];
extern u16 D_8012EDF8_strengthTable[];
extern s16 D_80135E78_roster[];
extern s16 D_80135E50_bestKoTimes[];

extern void Boxing_LoadHeads_80110464(void);
extern s16 Boxing_SelectBoxer_8010CE00(s16 id, s16 player, u16 flags);
extern void Boxing_BuildLadder_80117648(s16 playerId);
extern s32 Boxing_LadderScreen_8010EFBC(s16 sel);
extern s16 Boxing_RunGame_80116FCC(s16 arg);
extern void VSync(s32);
extern void Boxing_ClearScreen_801119F4(void);
extern void Boxing_ChampionEnding_801164FC(s16 digit);

s16 Boxing_Championship_801179EC(void) {
    Rec *rec;
    Rec tmp;
    s16 r;
    s16 n;
    s16 j;
    s16 t;

    D_80135E20_loadedModel = D_80135E22_loadedModelP2 = -1;
    Boxing_LoadHeads_80110464();
    t = Boxing_SelectBoxer_8010CE00(D_80135E48_player1Boxer, 0, 7);
    if (t >= 0) {
        D_80135E48_player1Boxer = t;
    }

    D_80146380_boxers[0].id = D_80135E48_player1Boxer;
    Boxing_BuildLadder_80117648(D_80135E48_player1Boxer);
    D_80135E32_championKOs = 0;
    D_80135E46_ladderPlace = 5;
    Boxing_LadderScreen_8010EFBC(5);

    for (;;) {
        n = D_80135E46_ladderPlace;
        { s32 m = n - 1; rec = &D_80147770_ladder[m]; }
        D_80146380_boxers[1].id = rec->id;

        if (n >= 2) {
            D_80135E2A_cpuStrength = D_8012EDF8_strengthTable[(s16)rec->id];
        } else {
            D_80135E2A_cpuStrength = 7;
        }

        r = Boxing_RunGame_80116FCC(0);
        if (r != 0) {
            break;
        }

        n = D_80135E46_ladderPlace;
        D_80147770_ladder[n].kos = D_80135E32_championKOs;

        switch (D_80135D88_matchResult) {
        case 0:
            D_80147770_ladder[n].win++;
            D_80147770_ladder[n - 1].lose++;
            break;
        case 1:
            D_80147770_ladder[n].lose++;
            D_80147770_ladder[n - 1].win++;
            break;
        }

        if (D_80135D88_matchResult != 0) {
            break;
        }

        r = D_80146380_boxers[1].id;
        if ((u16)r < 0x14) {
            for (j = 0; j < D_80135D18_rosterCount; j++) {
                if (D_80135E78_roster[j] == r) {
                    break;
                }
            }

            if (j == D_80135D18_rosterCount) {
                { s16 *tb = D_80135E78_roster; tb[j] = r; }
                D_80135E50_bestKoTimes[j] = 0x400;
                D_80135D18_rosterCount++;
            }

            t = D_80135E1C_clockSeconds + (D_80135E1E_round << 8);
            if (t < D_80135E50_bestKoTimes[j]) {
                D_80135E50_bestKoTimes[j] = t;
            }
        }

        tmp = D_80147770_ladder[D_80135E46_ladderPlace - 1];
        D_80147770_ladder[D_80135E46_ladderPlace - 1] = D_80147770_ladder[D_80135E46_ladderPlace];
        D_80147770_ladder[D_80135E46_ladderPlace] = tmp;

        if (--D_80135E46_ladderPlace == 0) {
            D_80135D04_options |= 0x40000;
            VSync(0);
            Boxing_ClearScreen_801119F4();
            VSync(0x1E);
            Boxing_ChampionEnding_801164FC(D_80135E32_championKOs);
            r = 0;
            break;
        }

        Boxing_LadderScreen_8010EFBC(D_80135E46_ladderPlace);
    }

    return r;
}
