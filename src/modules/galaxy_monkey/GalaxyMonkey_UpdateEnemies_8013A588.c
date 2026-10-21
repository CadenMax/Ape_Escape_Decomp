#include "ctx.h"
#include "galaxymonkey.h"
#include "game.h"

extern GalaxyEnemy D_8013F458_enemies[16];
extern Game D_800EC410_game;
extern MATRIX D_800E7DC0_projVerts;

extern void GalaxyMonkey_UpdateEnemy1_8013BC68(GalaxyBody *);
extern void GalaxyMonkey_UpdateEnemy2_8013BE9C(GalaxyBody *);
extern void GalaxyMonkey_UpdateEnemy3_8013C124(GalaxyBody *);
extern void GalaxyMonkey_UpdateEnemy5_8013C630(GalaxyBody *);
extern void GalaxyMonkey_UpdateEnemy4_8013C3A8(GalaxyBody *);
extern void GalaxyMonkey_CheckEnemyHits_8013A308(GalaxyEnemy *);
extern void GalaxyMonkey_DrawModelFlash_8013A900(u32 *, MATRIX *, GalaxyBody *);
extern void Model_Draw_80017CF4(u32 *, MATRIX *, GalaxyBody *);
extern void RoomModel_Draw_80017F1C(u32 *, MATRIX *, GalaxyBody *, s32);

void GalaxyMonkey_UpdateEnemies_8013A588(void) {
    s32 i;
    GalaxyEnemy *e = D_8013F458_enemies;

    for (i = 0; i < 16; i++, e++) {
        if (e->type) {
            GalaxyBody *item = &e->body;

            switch (e->type) {
            case 1:
                GalaxyMonkey_UpdateEnemy1_8013BC68(item);
                break;
            case 2:
                GalaxyMonkey_UpdateEnemy2_8013BE9C(item);
                break;
            case 3:
                GalaxyMonkey_UpdateEnemy3_8013C124(item);
                break;
            case 5:
                GalaxyMonkey_UpdateEnemy5_8013C630(item);
                break;
            case 4:
                GalaxyMonkey_UpdateEnemy4_8013C3A8(item);
                break;
            }

            GalaxyMonkey_CheckEnemyHits_8013A308(e);

            if (item->hit && !item->flashed) {
                item->hit = 0;
                item->flashed = 1;
                GalaxyMonkey_DrawModelFlash_8013A900(D_800EC410_game.ot, &D_800E7DC0_projVerts, item);
            } else {
                item->flashed = 0;

                switch (item->drawKind) {
                case 0:
                    Model_Draw_80017CF4(D_800EC410_game.ot, &D_800E7DC0_projVerts, item);
                    break;
                case 1:
                    RoomModel_Draw_80017F1C(D_800EC410_game.ot, &D_800E7DC0_projVerts, item, 6);
                    break;
                }
            }
        }
    }
}
