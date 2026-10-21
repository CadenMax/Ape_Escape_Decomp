#include "ctx.h"
#include "galaxymonkey.h"

extern s32 D_8013F424_spawnDir;
extern s32 D_8013F430_level;
extern GalaxyEnemy D_8013F458_enemies[];
extern GalaxyBody D_8013FEA0_enemyTemplates[];
extern void GalaxyMonkey_CopyWords_8013A7A0(void *dst, void *src, s32 len);

s32 GalaxyMonkey_SpawnEnemy_8013A7D4(s32 type, s16 *pos) {
    s32 i;
    GalaxyEnemy *e;
    s32 n;
    s32 speed;

    e = D_8013F458_enemies;
    n = (D_8013F430_level / 10) + 2;
    if (n > 0x10) {
        n = 0x10;
    }

    for (i = 0; i < n; i++, e++) {
        if (e->type == 0) {
            GalaxyMonkey_CopyWords_8013A7A0(&e->body, &D_8013FEA0_enemyTemplates[type], 0x74);
            speed = 0xA40;
            e->body.posX = pos[0];
            e->body.posY = pos[1];
            e->body.posZ = speed;
            e->body.moveX = 0;
            e->body.moveY = 0;
            *(s32 *)&e->body.dir = D_8013F424_spawnDir;
            e->type = type + 1;
            e->body.target = i & 1;
            return 0;
        }
    }

    return 1;
}
