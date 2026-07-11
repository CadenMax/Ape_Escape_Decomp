/* func_80012C70 - verified byte-identical */
void func_80012C70(unsigned char *a0, int a1, unsigned int a2) {
    unsigned int v1;
    a0[3] = 2;
    if (a1) {
        v1 = 0xE6000002;
    } else {
        v1 = 0xE6000000;
    }
    *(unsigned int *)(a0 + 4) = v1 | (a2 != 0);
    *(unsigned int *)(a0 + 8) = 0;
}
