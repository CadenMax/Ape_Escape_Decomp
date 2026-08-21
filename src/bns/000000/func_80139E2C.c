#include "ctx.h"

extern void func_8008C144(u16 *ptr);
extern u16 *D_8013C5E4;
extern u16 *D_8013C5D4;

void func_80139E2C(void) {
    func_8008C144(D_8013C5E4);
    func_8008C144(D_8013C5D4);
}
