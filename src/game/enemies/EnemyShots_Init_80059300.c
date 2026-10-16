// EnemyShots_Init_80059300 - verified byte-identical
extern char D_800B8DF0_enemyShots;

void EnemyShots_Init_80059300(void) {
    char *p;
    int i;

    i = 0xF;
    p = &D_800B8DF0_enemyShots;
    do {
        p[0xC] = 0;
        i -= 1;
        p += 0x30;
    } while (i >= 0);
}
