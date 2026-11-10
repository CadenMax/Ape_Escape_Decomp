#include "ctx.h"
#include "boxer.h"
#include "boxing.h"
#include "libetc.h"

// Data other files use too (declared in their headers), defined in the file that owns it.
s16 D_80135E46_ladderPlace = 0;
BoxingLadderSlot D_80147770_ladder[6];

s16 Boxing_Championship_801179EC(void) {
    BoxingLadderSlot *rec;
    BoxingLadderSlot tmp;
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
