#include "ctx.h"
#include "game.h"
#include "player.h"
#include "zako.h"

extern ZakoGen D_800E7860_zakoGen;
extern Zako D_800E6A20_zako[];
extern Player D_800EC2A0_player;
extern Game D_800EC410_game;
extern u16 D_800AE9D0_rand1;
extern u16 D_800AE9D2_rand2;

extern s32 Vec_Length_80046638(s32 arg0, s32 arg1, s32 arg2);
extern s32 Zako_SpawnType_80056BE4(s32 arg0, s32 arg1, s32 arg2);

void Zako_Generator2_80057A48(void) {
    Zako *z;
    s32 dist;

    if (D_800E7860_zakoGen.timer != 0) {
        D_800E7860_zakoGen.timer--;
    }

    if (D_800E7860_zakoGen.live < 3 && D_800E7860_zakoGen.timer == 0) {
        z = &D_800E6A20_zako[D_800E7860_zakoGen.slot];
        dist = Vec_Length_80046638(D_800EC2A0_player.posX - z->homeX, 0, D_800EC2A0_player.posZ - z->homeZ);

        if (z->type == 0x2E && Zako_SpawnType_80056BE4(z->type, 0, D_800E7860_zakoGen.slot) != 0) {
            D_800AE9D2_rand2 = D_800AE9D2_rand2 * 5 + 1;
            D_800E7860_zakoGen.timer = (((D_800AE9D2_rand2 >> 8) * 15) >> 7) + 0x1E;
            D_800E7860_zakoGen.live++;
        } else if (dist < z->searchRadius && z->areaRadius < dist &&
                   Zako_SpawnType_80056BE4(z->type, 0, D_800E7860_zakoGen.slot) != 0) {
            if (D_800EC410_game.room == 0x2C) {
                D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
                D_800E7860_zakoGen.timer = (D_800AE9D0_rand1 >> 8) + 0xF0;
            } else {
                D_800E7860_zakoGen.timer = 0;
            }

            D_800E7860_zakoGen.live++;
        }
    }
}
