/* func_8002B460 - verified byte-identical */
int func_8002B460(int a0, int a1, int a2, int a3) {
    int v0 = (a0 & 0x3) << 7;
    v0 |= (a1 & 0x3) << 5;
    v0 |= (a3 & 0x100) >> 4;
    v0 |= (a2 & 0x3FF) >> 6;
    v0 |= (a3 & 0x200) << 2;
    return v0;
}
