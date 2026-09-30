#include "ctx.h"
#include "game.h"

typedef struct {
    u8 pad0[0x4A];
    u8 unk4A;
    u8 unk4B;
    u8 pad4C[4];
    s32 unk50;
    u8 pad54[0x74 - 0x54];
} Item;

typedef struct {
    s32 active;
    Item item;
} Entry;

extern Entry D_8013F458_enemies[16];
extern Game D_800EC410_game;
extern MATRIX D_800E7DC0_projVerts;

extern void GalaxyMonkey_UpdateEnemy1_8013BC68(Item *);
extern void GalaxyMonkey_UpdateEnemy2_8013BE9C(Item *);
extern void GalaxyMonkey_UpdateEnemy3_8013C124(Item *);
extern void GalaxyMonkey_UpdateEnemy5_8013C630(Item *);
extern void GalaxyMonkey_UpdateEnemy4_8013C3A8(Item *);
extern void GalaxyMonkey_CheckEnemyHits_8013A308(Entry *);
extern void GalaxyMonkey_DrawModelFlash_8013A900(u32 *, MATRIX *, Item *);
extern void Model_Draw_80017CF4(u32 *, MATRIX *, Item *);
extern void RoomModel_Draw_80017F1C(u32 *, MATRIX *, Item *, s32);

void GalaxyMonkey_UpdateEnemies_8013A588(void) {
    s32 i;
    Entry *e = D_8013F458_enemies;

    for (i = 0; i < 16; i++, e++) {
        if (e->active) {
            Item *item = &e->item;
            switch (e->active) {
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
            if (item->unk4A && !item->unk4B) {
                item->unk4A = 0;
                item->unk4B = 1;
                GalaxyMonkey_DrawModelFlash_8013A900(D_800EC410_game.ot, &D_800E7DC0_projVerts, item);
            } else {
                item->unk4B = 0;
                switch (item->unk50) {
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
