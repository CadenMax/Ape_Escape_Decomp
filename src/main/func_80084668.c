#include "ctx.h"

typedef struct Unk800EC410 {
    u8 pad0[0x8100];
    s32 unk8100;
} Unk800EC410;

extern Unk800EC410 D_800EC410;

extern void func_80083D88(void);
extern void func_8008442C(void);

void func_80084668(void) {
    if (D_800EC410.unk8100 == 0) {
        func_80083D88();
    }
    func_8008442C();
}
