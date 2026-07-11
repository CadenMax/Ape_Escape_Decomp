/* func_80065948 - verified byte-identical */
extern unsigned short D_800EC3D8;

int func_80065948(void) {
    return ((D_800EC3D8 >> 12) ^ 1) < 1;
}
