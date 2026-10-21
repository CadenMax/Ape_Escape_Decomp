#include "ctx.h"
#include "zako.h"

typedef struct Unk8013F018 {
    s16 x;                              // 0x00 ZakoType6BPuff.x
    s16 y;                              // 0x02 ZakoType6BPuff.y
    s16 z;                              // 0x04 ZakoType6BPuff.z
    u8  unk06[0xC]; // 0x06
    s8  owner;                          // 0x12 ZakoType6BPuff.owner: slot of the emitting zako
} Unk8013F018;

extern Zako D_800E6A20_zako[];
extern s32 D_800EC2C8_playerPosY;

extern s32 Player_WithinXZ_80057114(s32, s32, s32);
extern void Zako_AddHitSphere_8005815C(Zako *, s32, s32, s32, s32, s32, s32);

void ZakoAI_Type6B_PuffHitTest_8013F018(Unk8013F018 *puff) {
    Zako *owner;
    s16 y;
    s32 dy;

    owner = &D_800E6A20_zako[puff->owner];

    if (Player_WithinXZ_80057114(puff->x, puff->z, 0xC8) != 0) {
        y = puff->y;
        dy = (y - D_800EC2C8_playerPosY) + 0x7D;
        if (dy < 0) {
            dy = -dy;
        }

        if (dy < 0xC9) {
            Zako_AddHitSphere_8005815C(owner, 0x64, puff->x, y, puff->z, 0x201, 0x202);
        }
    }
}
