/* func_8002A430 - verified byte-identical */
extern unsigned int *D_800A8A24;
extern unsigned int *D_800A8A28;

unsigned int func_8002A430(unsigned int a0) {
    *D_800A8A28 = a0 | 0x10000000;
    return *D_800A8A24 & 0xFFFFFF;
}
