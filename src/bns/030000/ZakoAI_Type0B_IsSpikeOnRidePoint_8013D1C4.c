#include "ctx.h"

typedef struct {
    u8 pad[8];
    s16 x;
    s16 y;
    s16 z;
} Position;

extern Position D_800E7860_zakoGen;
extern s32 D_800EC2C8_playerPosY;
extern s32 Player_WithinXZ_80057114(s32, s32, s32);
extern s32 abs(s32);

s32 ZakoAI_Type0B_IsSpikeOnRidePoint_8013D1C4(void)
{
    s32 distance;
    s32 result;

    distance = abs(D_800E7860_zakoGen.y - D_800EC2C8_playerPosY);
    result = 0;
    if (distance < 50) {
        result = Player_WithinXZ_80057114(D_800E7860_zakoGen.x, D_800E7860_zakoGen.z, 200) != 0;
    }
    return result;
}
