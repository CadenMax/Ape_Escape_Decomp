/* func_8002D1AC - verified byte-identical */
extern void func_8002D918(unsigned char *a0, unsigned int a1);
extern void func_8002D938(unsigned char *a0, unsigned int a1);
extern void func_8002D958(unsigned char *a0, unsigned int a1);
extern void func_8002D978(unsigned char *a0);

void func_8002D1AC(unsigned char *a0) {
    unsigned char v1 = a0[0x46];

    switch (v1) {
    case 2:
        func_8002D918(a0, a0[0x47]);
        break;
    case 3:
        func_8002D938(a0, a0[0x47]);
        break;
    case 4:
        if (a0[0x48] == 0) {
            func_8002D958(a0, a0[0x47]);
        } else {
            func_8002D978(a0);
        }
        break;
    }
}
