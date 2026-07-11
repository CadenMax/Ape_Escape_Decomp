/* func_80071158 - verified byte-identical */
extern char D_800BB9E0;

void func_80071158(void) {
    int var_v1;
    char *var_v0;
    char *base;

    var_v1 = 0xB;
    base = &D_800BB9E0;
    __asm__("" : "=r"(base) : "0"(base));
    var_v0 = base + 0x2EC;
    do {
        *(var_v0 + 0x3C) = 0;
        var_v1 += -1;
        var_v0 += -0x44;
    } while (var_v1 >= 0);
}
