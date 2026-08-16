/* func_8008C0E0 - verified byte-identical */
extern char D_800DF858;

int func_8008C0E0(int arg0) {
    int temp = (arg0 + 3) >> 2;
    temp <<= 2;
    return (int)&D_800DF858 - temp;
}
