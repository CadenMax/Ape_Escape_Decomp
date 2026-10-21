#include "ctx.h"
#include "room53boss.h"
#include "player.h"

extern Room53BossPart D_801407F0_bossPart7[];
extern u8 D_80140458_dormantScale[];
extern Player D_800EC2A0_player;

extern s32 SpecterLand_Room53Boss_DrawPart_8013D43C(Room53BossPart *, void *, s32);
extern void SpecterLand_Room53Boss_KnockbackPlayer_8013F694(Room53BossPart *, s32);
extern void SpecterLand_Room53Boss_UpdatePlayerKnockback_8013F520(void);
extern void SpecterLand_Room53Boss_DrawZaps_8013E650(void);

void SpecterLand_Room53Boss_UpdateDormant_8013FC8C(void) {
    s32 i;
    SVECTOR v;
    Room53BossPart *o;

    for (i = 0; i < 1; i++) {
        D_801407F0_bossPart7[i].animFrame = 0;
        SpecterLand_Room53Boss_DrawPart_8013D43C(&D_801407F0_bossPart7[i], D_80140458_dormantScale, 0);
    }

    o = D_801407F0_bossPart7;
    v.vy = 0;
    v.vx = D_800EC2A0_player.posX - o->posX;
    v.vz = D_800EC2A0_player.posZ - o->posZ;
    if (v.vx * v.vx + v.vz * v.vz <= 0x19C98F) {
        SpecterLand_Room53Boss_KnockbackPlayer_8013F694(o, 0x14);
    }

    SpecterLand_Room53Boss_UpdatePlayerKnockback_8013F520();
    SpecterLand_Room53Boss_DrawZaps_8013E650();
}
