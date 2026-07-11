/* func_80023FC8 - verified byte-identical */
extern int D_800A6DA0;

int func_80023FC8(int a0)
{
    int old = D_800A6DA0;
    D_800A6DA0 = a0;
    return old;
}
