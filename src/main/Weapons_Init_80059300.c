/* Weapons_Init_80059300 - verified byte-identical */
extern char D_800B8DF0_weapons;

void Weapons_Init_80059300(void) {
    char *var_v0;
    int var_v1;

    var_v1 = 0xF;
    var_v0 = &D_800B8DF0_weapons;
    do {
        var_v0[0xC] = 0;
        var_v1 -= 1;
        var_v0 += 0x30;
    } while (var_v1 >= 0);
}
