/* func_800281B0 - verified byte-identical */
extern int D_800A71F0;

int func_800281B0(int a0)
{
    int old = D_800A71F0;
    D_800A71F0 = a0;
    return old;
}
