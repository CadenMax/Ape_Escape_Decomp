/* func_8002E8CC - verified byte-identical */
extern unsigned short *D_800A9C48;

unsigned short func_8002E8CC(unsigned short a0) {
    unsigned short old = *D_800A9C48;
    *D_800A9C48 = a0;
    return old;
}
