/* func_80024084 - verified byte-identical */
extern int D_800A6D98;

int func_80024084(int a0)
{
    int old = D_800A6D98;
    D_800A6D98 = a0;
    return old;
}
