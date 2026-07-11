/* func_8002A3E8 - verified byte-identical */
void func_8002A3E8(int a0) {
    extern int D_800A8A28;
    extern int D_800A8A2C;
    extern int D_800A8A30;
    extern int D_800A8A34;

    int v1 = 0x4000002;
    int* ptr = (int*)D_800A8A28;
    *ptr = v1;

    ptr = (int*)D_800A8A2C;
    *ptr = a0;

    ptr = (int*)D_800A8A30;
    *ptr = 0;

    v1 = 0x1000401;
    ptr = (int*)D_800A8A34;
    *ptr = v1;
}
