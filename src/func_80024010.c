/* func_80024010 - verified byte-identical */
extern int D_800A6E3C[];
extern int D_800A3CC0;

int *func_80024010(unsigned int a0)
{
    a0 = a0 & 0xFF;
    if (a0 >= 7) {
        return &D_800A3CC0;
    }
    return (int *)D_800A6E3C[a0];
}
