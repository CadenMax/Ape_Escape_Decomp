#include "ctx.h"
#include "player.h"

typedef struct Entity {
    u8 pad00[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 pad30[0x30];
    s16 unk60;
    s16 unk62;
    s16 unk64;
} Entity;

extern s32 D_800EC2C8_playerPosY;
extern Player D_800EC2A0_player;
extern void ZakoAI_Type56_SatelliteTurnToward_8013E098(Entity *, s16, s16);
extern int abs(int);

void ZakoAI_Type56_SatelliteChase_8013E1A4(Entity *arg0) {
    s32 now;
    s32 base;
    s32 diff;

    now = D_800EC2C8_playerPosY;
    base = arg0->unk28;
    diff = (now - base) - 0x32;
    if (abs(diff) >= 0xD) {
        if (diff > 0) {
            arg0->unk28 = base + 0xC;
        } else if (diff < 0) {
            arg0->unk28 = base - 0xC;
        }
    }
    ZakoAI_Type56_SatelliteTurnToward_8013E098(arg0, (s16) (D_800EC2A0_player.posX - arg0->unk24), (s16) (D_800EC2A0_player.posZ - arg0->unk2C));
    arg0->unk24 += (arg0->unk60 * 5) >> 9;
    arg0->unk2C += (arg0->unk64 * 5) >> 9;
}
