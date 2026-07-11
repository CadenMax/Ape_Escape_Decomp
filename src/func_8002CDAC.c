/* func_8002CDAC - verified byte-identical */
extern void func_8002D904(unsigned char *a0);
extern void func_8002D918(unsigned char *a0, unsigned char a1);
extern void func_8002D958(unsigned char *a0, unsigned char a1);

void func_8002CDAC(unsigned char *a0) {
    int c;
    c = a0[0x46];
    switch (c) {
    case 2:
        func_8002D904(a0);
        break;
    case 3:
        func_8002D918(a0, a0[0xE4]);
        break;
    case 4:
        func_8002D958(a0, a0[0x47]);
        break;
    }
}
