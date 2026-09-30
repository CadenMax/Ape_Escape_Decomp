#include "ctx.h"
#include "player.h"
#include "zako.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
} Struct800E7860;

extern Struct800E7860 D_800E7860_zakoGen;
extern Zako D_800E6A20_zako[];
extern Player D_800EC2A0_player;
extern u16 D_800AE9D0_rand1;
extern u16 D_800AE9D2_rand2;

extern s32 Zako_SpawnType_80056BE4(s32 arg0, s32 *arg1, s32 arg2);
extern s32 Math_InSquareXZ_80056E9C(s32, s32, s32);
extern s32 func_8002FB70(s32);
extern s32 func_8002FC40(s32);

void Zako_Generator1Spawn_800576A8(s32 type, s32 genX, s32 genZ) {
    s32 pos[3];
    s16 x;
    s16 z;
    s16 angle;
    s32 dist;

    x = (s16) genX;
    z = (s16) genZ;

    if (Math_InSquareXZ_80056E9C(D_800EC2A0_player.posX - x, D_800EC2A0_player.posZ - z, D_800E6A20_zako[D_800E7860_zakoGen.unk2].searchRadius) != 0) {
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        angle = (((D_800AE9D0_rand1 >> 8) << 12) / 255) % 4096;
        D_800AE9D2_rand2 = D_800AE9D2_rand2 * 5 + 1;
        dist = (D_800AE9D2_rand2 >> 8) + 400;
        pos[0] = D_800EC2A0_player.posX + ((func_8002FB70(angle) * dist) >> 12);
        pos[2] = D_800EC2A0_player.posZ + ((func_8002FC40(angle) * dist) >> 12);
        pos[1] = D_800EC2A0_player.posY - 0xFA0;
    } else {
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        angle = (((D_800AE9D0_rand1 >> 8) << 12) / 255) % 4096;
        pos[0] = x + ((func_8002FB70(angle) * D_800E6A20_zako[D_800E7860_zakoGen.unk2].searchRadius) >> 12);
        pos[2] = z + ((func_8002FC40(angle) * D_800E6A20_zako[D_800E7860_zakoGen.unk2].searchRadius) >> 12);
        pos[1] = D_800EC2A0_player.posY - 0xFA0;
    }
    if (Zako_SpawnType_80056BE4((s16) type, pos, D_800E7860_zakoGen.unk2) != 0) {
        D_800E7860_zakoGen.unk1++;
    }
}
