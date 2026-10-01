#include "ctx.h"

extern void func_8011D5C8(void);
extern void func_8011D7F0(int);
extern s32 D_8016A250_packToc;

void Boxing_InitCd_80111EC4(void) {
    func_8011D5C8();
    func_8011D7F0(0);
    D_8016A250_packToc = 0;
}
