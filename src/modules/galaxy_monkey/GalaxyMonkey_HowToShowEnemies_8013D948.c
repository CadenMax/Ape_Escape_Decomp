#include "ctx.h"
#include "galaxymonkey.h"
#include "game.h"

extern GalaxyBody D_8013FEA0_enemyTemplates[5];
extern Game D_800EC410_game;
extern MATRIX D_800E7DC0_projVerts;
extern u8 D_8013EF64_str200Points[];
extern u8 D_8013EF74_str400Points[];
extern u8 D_8013EF84_str800Points[];
extern u8 D_8013EF94_strUnknownPoints[];
extern u8 D_8013EFA4_str100Points[];

extern void GalaxyMonkey_UpdateEnemy1_8013BC68(GalaxyBody *);
extern void GalaxyMonkey_UpdateEnemy2_8013BE9C(GalaxyBody *);
extern void GalaxyMonkey_UpdateEnemy3_8013C124(GalaxyBody *);
extern void GalaxyMonkey_UpdateEnemy4_8013C3A8(GalaxyBody *);
extern void GalaxyMonkey_UpdateEnemy5_8013C630(GalaxyBody *);
extern void GalaxyMonkey_SetTextPalette_80138390(s32);
extern void GalaxyMonkey_DrawText_801383A8(s32, s32, u8 *, s32);
extern void Model_Draw_80017CF4(u32 *, MATRIX *, GalaxyBody *);
extern void RoomModel_Draw_80017F1C(u32 *, MATRIX *, GalaxyBody *, s32);

void GalaxyMonkey_HowToShowEnemies_8013D948(void) {
    s32 i;
    GalaxyBody *it;

    for (i = 0; i < 5; i++) {
        s32 x, v;
        it = &D_8013FEA0_enemyTemplates[i];
        it->posX -= 0x20;
        x = it->posX;

        if (D_800EC410_game.frame < 0x980) {
            v = x < -0x300 ? -0x300 : (x > 0x1000 ? 0x1000 : x);
        } else {
            v = x < -0x1000 ? -0x1000 : (x > 0x1000 ? 0x1000 : x);
        }

        it->posX = v;

        switch (i) {
        case 0:
            GalaxyMonkey_UpdateEnemy1_8013BC68(it);
            GalaxyMonkey_SetTextPalette_80138390(0);
            GalaxyMonkey_DrawText_801383A8((it->posX >> 3) + 0xF0, 0x34, D_8013EF64_str200Points, 0x808080);
            break;
        case 1:
            GalaxyMonkey_UpdateEnemy2_8013BE9C(it);
            GalaxyMonkey_SetTextPalette_80138390(1);
            GalaxyMonkey_DrawText_801383A8((it->posX >> 3) + 0xF0, 0x56, D_8013EF74_str400Points, 0x808080);
            break;
        case 2:
            GalaxyMonkey_UpdateEnemy3_8013C124(it);
            GalaxyMonkey_SetTextPalette_80138390(0);
            GalaxyMonkey_DrawText_801383A8((it->posX >> 3) + 0xF0, 0x78, D_8013EF84_str800Points, 0x808080);
            break;
        case 3:
            GalaxyMonkey_UpdateEnemy4_8013C3A8(it);
            GalaxyMonkey_SetTextPalette_80138390(1);
            GalaxyMonkey_DrawText_801383A8((it->posX >> 3) + 0xF0, 0x9A, D_8013EF94_strUnknownPoints, 0x808080);
            break;
        case 4:
            GalaxyMonkey_UpdateEnemy5_8013C630(it);
            GalaxyMonkey_SetTextPalette_80138390(0);
            GalaxyMonkey_DrawText_801383A8((it->posX >> 3) + 0xF0, 0xBC, D_8013EFA4_str100Points, 0x808080);
            break;
        }

        switch (it->drawKind) {
        case 0:
            Model_Draw_80017CF4(D_800EC410_game.ot, &D_800E7DC0_projVerts, it);
            break;
        case 1:
            RoomModel_Draw_80017F1C(D_800EC410_game.ot, &D_800E7DC0_projVerts, it, 6);
            break;
        }
    }
}
