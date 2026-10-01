#include "ctx.h"
#include "galaxymonkey.h"
extern GalaxyEnemy D_8013F458_enemies[16];
extern void Effect_Spawn_80069918(s32, SVECTOR*);
void GalaxyMonkey_ExplodeAllEnemies_80136000(void) {
    s32 i;
    SVECTOR pos;
    
    for (i=0;i<16;i++) {
        if (D_8013F458_enemies[i].type) {
            GalaxyBody* p = &D_8013F458_enemies[i].body;
            pos.vx = p->posX >> 1;
            pos.vy = p->posY >> 1;
            pos.vz = p->posZ >> 1;
            Effect_Spawn_80069918(0x105, &pos);
            D_8013F458_enemies[i].type = 0;
        }
    }
}
