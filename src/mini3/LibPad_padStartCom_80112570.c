#include "ctx.h"

extern volatile s32 D_80118C38;
extern u8 D_8011CAE0[];
extern s32 D_8011CAF0[];
extern volatile s32 *D_80118C60_intrStat;
extern s32 D_80118C34_padPorts;
extern void (*D_80118C04)(s32);
extern void func_8010DD00(void);
extern void func_8010DD10(void);
extern void func_80112E34(s32, void *);
extern void func_80112E24(s32, void *);
extern void func_801111B0(s32, s32);

// Psy-Q LIBPAD _padStartCom, op-for-op twin of main/mini1/mini2.
void LibPad_padStartCom_80112570(void) {
    volatile s32 *p;
    s32 *q;
    D_80118C38 = 0;
    func_8010DD00();
    func_80112E34(2, D_8011CAE0);
    func_80112E24(2, D_8011CAE0);
    p = D_80118C60_intrStat;
    p[0] = -2;
    p[1] |= 1;
    func_801111B0(3, 0);
    func_8010DD10();
    D_80118C04(D_80118C34_padPorts);
    D_80118C04(D_80118C34_padPorts + 0xF0);
    q = D_8011CAF0;
    q[1] = 0;
    q[0] = 0;
    D_80118C38 = 1;
}
