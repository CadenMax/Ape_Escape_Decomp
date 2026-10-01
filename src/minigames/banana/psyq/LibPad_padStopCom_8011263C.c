#include "ctx.h"

extern void func_8010DD00(void);
extern void func_801111B0(int, int);
extern void func_80112E34(int, void *);
extern void func_8010DD10(void);
extern u8 D_8011CAE0_vsyncParam[];

// Psy-Q LIBPAD _padStopCom, op-for-op twin of main/mini1/mini2.
void LibPad_padStopCom_8011263C(void) {
    func_8010DD00();
    func_801111B0(3, 1);
    func_80112E34(2, D_8011CAE0_vsyncParam);
    func_8010DD10();
}
