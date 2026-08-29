#include "ctx.h"

typedef struct Foo {
    unsigned char unk0[0x815C];
    unsigned short unk815C;
} Foo;

extern short D_800EC388;
extern unsigned short D_800AE9D0;
extern unsigned char D_800F5281;
extern Foo D_800EC410;

extern void func_80083B78(int, int, int, int);

void func_8013DE94(int arg0) {
    int var_a2;
    unsigned int temp;

    var_a2 = 1;
    if (D_800EC388 >= 3) {
        temp = (D_800AE9D0 * 5) + 1;
        D_800AE9D0 = temp;
        if ((temp >> 8) & 1) {
            var_a2 = 6;
            if (D_800EC410.unk815C == D_800F5281) {
                var_a2 = 3;
            }
        }
    }
    func_80083B78(var_a2, arg0, 3, 0);
}
