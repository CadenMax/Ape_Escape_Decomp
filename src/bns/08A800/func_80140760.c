#include "ctx.h"

extern u8 D_80143F04;
extern u8 D_80143D70;
extern void func_8014097C(u8 *);
extern void Camera_Shake_80048A20(int);

void func_80140760(void) {
    D_80143F04 = 0;
    func_8014097C(&D_80143D70);
    Camera_Shake_80048A20(1);
}
