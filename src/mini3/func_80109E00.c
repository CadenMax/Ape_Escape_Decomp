#include "ctx.h"

typedef struct {
    s16 x, y, w, h;
} Rect;

extern u32 *D_8011654C;
extern u32 *D_80116550;
extern u32 *D_80116554;
extern u32 *D_80116558;
extern u32 *D_8011655C;
extern u32 *D_80116560;
extern u32 *D_80116564;
extern u32 *D_80116568;
extern u32 *D_8011656C;
extern s16 D_8011644C;
extern s16 D_8011644E;
extern u32 D_80118D08[];
extern u32 D_80118D30[];
extern u8 D_80118D50[];
extern void func_8010AE7C(void);
extern s32 func_8010AEB0(void);
extern u32 func_8010A68C(u32);
extern void func_8010A644(u32 *);

// Psy-Q LIBGPU sys.obj internal, same code as main's LIBGPU_SYS_1834: clears an ordering table through DMA channel 6 (0x11000002) and waits with the GPU timeout.
s32 func_80109E00(u32 *ot, s32 n) {
    *D_8011656C |= 0x08000000;
    *D_80116568 = 0;
    *D_80116560 = (u32)&ot[n - 1];
    *D_80116564 = n;
    *D_80116568 = 0x11000002;
    func_8010AE7C();
    while (*D_80116568 & 0x01000000) {
        if (func_8010AEB0()) {
            return -1;
        }
    }
    return n;
}
