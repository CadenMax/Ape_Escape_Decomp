#include "ctx.h"
#include "player.h"
#include "zako.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
} UnkE7860;

extern Zako D_800E6A20_zako[];
extern UnkE7860 D_800E7860_zakoGen;
extern u16 D_800AE9D0_rand1;
extern Player D_800EC2A0_player;

extern s32 Math_InSquareXZ_80056E9C(s32, s32, s32);
extern void Zako_Generator1Spawn_800576A8(s32, s32, s32);

void Zako_Generator1_8005795C(void) {
    u16 x;
    u16 z;

    x = D_800E6A20_zako[D_800E7860_zakoGen.unk2].homeX;
    z = D_800E6A20_zako[D_800E7860_zakoGen.unk2].homeZ;
    if (D_800E7860_zakoGen.unk1 < 3) {
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        if (((D_800AE9D0_rand1 >> 8) & 0xF) == 0) {
            if (Math_InSquareXZ_80056E9C(D_800EC2A0_player.posX - (s16) x, D_800EC2A0_player.posZ - (s16) z, D_800E6A20_zako[D_800E7860_zakoGen.unk2].areaRadius) != 0) {
                Zako_Generator1Spawn_800576A8(0x23, (s16) x, (s16) z);
            }
        }
    }
}
