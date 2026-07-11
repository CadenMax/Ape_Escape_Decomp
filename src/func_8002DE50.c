/* func_8002DE50 - verified byte-identical */
extern unsigned int D_800B4DA4;
extern unsigned int D_800B4DA0;

void func_8002DE50(unsigned int a0) {
    unsigned short v0 = *(volatile unsigned short *)0x1F801120;
    D_800B4DA4 = a0;
    D_800B4DA0 = v0;
}
