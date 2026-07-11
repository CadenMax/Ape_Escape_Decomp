/* func_8002FB70 - verified byte-identical */
extern int func_8002FBAC(int);

int func_8002FB70(int a0) {
    if (a0 < 0) {
        return -func_8002FBAC((-a0) & 0xFFF);
    }
    return func_8002FBAC(a0 & 0xFFF);
}
