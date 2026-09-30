#include "ctx.h"

typedef struct {
    u8 pad[0xF0];
} Pad;

extern s32 (*D_80118C14)(s32);
extern void func_80112E44(s32, s32, s32);
extern s32 D_80118C54;
extern s32 D_80118C50;
extern s32 D_80118C38;
extern s32 D_8011CAF0[];
extern s32 D_8011CAF4[];
extern Pad *D_80118C34_padPorts;
extern void (*D_80118C04)(Pad *);

void PadSetAct_801121F4(s32 arg0, s32 arg1, s32 arg2) {
    func_80112E44(D_80118C14(arg0), arg1, arg2);
}
