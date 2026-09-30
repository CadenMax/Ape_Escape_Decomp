#include "ctx.h"

extern volatile s32 *D_80116550;
extern volatile s32 *D_80116554;
extern volatile s32 *D_8011655C;
extern volatile s32 *D_8011656C;
extern volatile s32 D_80116570;
extern volatile s32 D_80116574;
extern s32 D_80116580;
extern s32 D_80116584;
extern volatile s32 D_80116588;
extern char D_80100474[];
extern s32 func_80110F90(s32);
extern void func_8010B550(char *, ...);
extern s32 func_8011133C(s32);

// Psy-Q LIBGPU sys.obj internal, same code as main's LIBGPU_SYS_28E4: GPU timeout check: prints 'GPU timeout:que=%d,stat=...' and resets the GPU, returns -1.
s32 func_8010AEB0(void) {
    if (D_80116584 < func_80110F90(-1) || D_80116588++ > 0xF0000) {
        *D_80116550;
        func_8010B550(D_80100474, (D_80116570 - D_80116574) & 0x3F, *D_80116550, *D_8011655C, *D_80116554);
        D_80116580 = func_8011133C(0);
        D_80116574 = 0;
        D_80116570 = D_80116574;
        *D_8011655C = 0x401;
        *D_8011656C |= 0x800;
        *D_80116550 = 0x2000000;
        *D_80116550 = 0x1000000;
        func_8011133C(D_80116580);
        return -1;
    }
    return 0;
}
