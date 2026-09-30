#include "ctx.h"
#include "player.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u8  unk6;
    u8  unk7;
    u8  unk8;
    u8  pad[3];
} Effect;

extern Effect D_80140D00_lockOns[];
extern Player D_800EC2A0_player;
extern void Sound_PlaySE_800878D0(s32, s32, Player *, s32);

void SpecterLand_Boss1_StartLockOn_8013E8E4(void) {
    s32 i = 3;
    Effect *p = D_80140D00_lockOns;
    s32 flag = 1;
    s32 type = 0x1B;
    Player *src = &D_800EC2A0_player;
    s32 alpha = 0x40;

    do {
        i--;
        if (p->unk6 == 0) {
            p->unk6 = flag;
            p->unk7 = type;
            p->unk0 = src->posX;
            p->unk2 = src->posY - 0x40;
            p->unk4 = src->posZ;
            p->unk8 = alpha;
            Sound_PlaySE_800878D0(0x18, i, src, flag);
            return;
        }
        p++;
    } while (i >= 0);
}
