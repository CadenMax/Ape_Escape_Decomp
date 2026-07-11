/* func_8002EE10 - verified byte-identical */
extern int D_800A9C60;

int func_8002EE10(int a0)
{
    int old = D_800A9C60;
    D_800A9C60 = a0;
    return old;
}
