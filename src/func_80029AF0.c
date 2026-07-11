/* func_80029AF0 - verified byte-identical */
int func_80029AF0(int a0, int a1) {
    int x;
    a1 = (a1 & 0x7FF) << 11;
    x = (a0 & 0x7FF) | 0xE5000000;
    return a1 | x;
}
