/* func_80024098 - verified byte-identical */
extern int D_800A6D9C;

int func_80024098(int a0) {
    int old = D_800A6D9C;
    D_800A6D9C = a0;
    return old;
}
