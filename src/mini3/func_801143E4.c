#include "ctx.h"
extern void *D_80118C18;
extern void *D_80118C1C;
extern void *D_80118C20;
extern s32 func_80114418();
extern s32 func_8011482C();
extern s32 func_801144EC();
void func_801143E4(void) {
    D_80118C18 = func_80114418;
    D_80118C1C = func_8011482C;
    D_80118C20 = func_801144EC;
}
