#include "ctx.h"
#include "zako.h"

typedef struct Unk80140380 {
    s32 unk00;
    s32 unk04;
} Unk80140380;

extern u16 D_800AE9D0_rand1;
extern void ZakoAI_Type08_MuzzlePos_80140380(Zako *, Unk80140380 *, s32);
extern void ZakoAI_Type08_SpawnBolt_80140274(Unk80140380 *, SVECTOR *);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void func_8006E614(void *, s32, s32, s32);

void ZakoAI_Type08_ChargeFX_801403E8(Zako *arg0) {
    SVECTOR sp10;
    Unk80140380 sp18;
    u8 c;

    c = arg0->countdown;
    if (c >= 0x41) {
        if ((c & 3) == 0) {
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            sp10.vx = arg0->velX + ((D_800AE9D0_rand1 >> 8) - 0x80) * 2;
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            sp10.vy = arg0->velY - ((D_800AE9D0_rand1 >> 8) - 0x80) * 2;
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            sp10.vz = arg0->velZ + ((D_800AE9D0_rand1 >> 8) - 0x80) * 2;
            ZakoAI_Type08_MuzzlePos_80140380(arg0, &sp18, 0x72);
            ZakoAI_Type08_SpawnBolt_80140274(&sp18, &sp10);
        }
        if (arg0->countdown >= 0x4B) {
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            if (((D_800AE9D0_rand1 >> 8) & 3) == 0) {
                Obj_PlaySE_80055424(arg0, 0x5B);
            }
        }
    } else {
        u8 d;

        d = 0x40 - c;
        if (c == 0x40) {
            Obj_PlaySE_80055424(arg0, 0x8E);
        }
        func_8006E614(&arg0->velX, arg0->countdown * 24, 4, (d << 16) | (d << 8) | d);
        arg0->countdown = arg0->countdown * 3 / 4;
    }
}
