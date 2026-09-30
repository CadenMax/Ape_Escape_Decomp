#include "ctx.h"
#include "player.h"

typedef struct {
    u8 pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 pad30[0x5C - 0x30];
    s16 unk5C;
    u8 pad5E[0x80 - 0x5E];
} Actor;

extern Actor D_801407F0_bossPart7[];
extern u8 D_80140458_dormantScale[];
extern Player D_800EC2A0_player;

extern s32 SpecterLand_Boss1_DrawPart_8013D43C(Actor *, void *, s32);
extern void SpecterLand_Boss1_KnockbackPlayer_8013F694(Actor *, s32);
extern void SpecterLand_Boss1_UpdatePlayerKnockback_8013F520(void);
extern void SpecterLand_Boss1_DrawZaps_8013E650(void);

void SpecterLand_Boss1_UpdateDormant_8013FC8C(void) {
    s32 i;
    SVECTOR v;
    Actor *o;

    for (i = 0; i < 1; i++) {
        D_801407F0_bossPart7[i].unk5C = 0;
        SpecterLand_Boss1_DrawPart_8013D43C(&D_801407F0_bossPart7[i], D_80140458_dormantScale, 0);
    }
    o = D_801407F0_bossPart7;
    v.vy = 0;
    v.vx = D_800EC2A0_player.posX - o->unk24;
    v.vz = D_800EC2A0_player.posZ - o->unk2C;
    if (v.vx * v.vx + v.vz * v.vz <= 0x19C98F) {
        SpecterLand_Boss1_KnockbackPlayer_8013F694(o, 0x14);
    }
    SpecterLand_Boss1_UpdatePlayerKnockback_8013F520();
    SpecterLand_Boss1_DrawZaps_8013E650();
}
