#include "ctx.h"

typedef struct {
    u8 pad[0x80];
} Obj;

extern u16 D_800BCEC0;
extern s16 D_800BCE40;
extern s16 D_80179D58[];
extern Obj D_80141E30[];
extern void func_80112690(Obj *, s16);
extern void func_801167E8(void);
extern void func_8010ED98(void);
extern void func_80112454(void);

void func_80115C48(void) {
    s16 i;

    if (D_800BCEC0 & 0x400) {
        for (i = 0; i < D_800BCE40; i++) {
            func_80112690(&D_80141E30[D_80179D58[i]], D_80179D58[i]);
        }
    } else {
        for (i = 0; i < 5; i++) {
            func_80112690(&D_80141E30[i], i);
        }
    }
    func_801167E8();
    func_8010ED98();
    func_80112454();
}
