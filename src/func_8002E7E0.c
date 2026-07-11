/* func_8002E7E0 - verified byte-identical */
extern char *D_800A9C40;

void func_8002E7E0(int arg0) {
    void (*fp)(int, int);
    fp = *(void (**)(int, int))(D_800A9C40 + 0x14);
    fp(4, arg0);
}
