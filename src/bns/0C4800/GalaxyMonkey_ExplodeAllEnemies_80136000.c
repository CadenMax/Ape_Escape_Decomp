#include "ctx.h"
typedef struct { char pad[0x24]; s32 x,y,z; char rest[0x44]; } Item;
typedef struct { s32 active; Item item; } Entry;
extern Entry D_8013F458_enemies[16];
extern void Effect_Spawn_80069918(s32, SVECTOR*);
void GalaxyMonkey_ExplodeAllEnemies_80136000(void) {
    s32 i;
    SVECTOR pos;
    
    for (i=0;i<16;i++) {
        if (D_8013F458_enemies[i].active) {
            Item* p = &D_8013F458_enemies[i].item;
            pos.vx = p->x >> 1;
            pos.vy = p->y >> 1;
            pos.vz = p->z >> 1;
            Effect_Spawn_80069918(0x105, &pos);
            D_8013F458_enemies[i].active = 0;
        }
    }
}
