#include "ctx.h"

typedef struct {
    s32 (*exec)(u32 *, u32);
    u32 *param_p;
    u32 mode;
    u32 param[21];
} Que;

typedef struct {
    u8 unk0;
    u8 intr;
    u8 debug;
    u8 pad3[5];
    s32 unk8;
    s32 unkC;
} GEnv;

extern GEnv D_80116448;
extern volatile s32 D_80116570;
extern volatile s32 D_80116574;
extern s32 D_80116578;
extern volatile u32 *D_8011655C;
extern volatile u32 *D_80116550;
extern volatile Que D_80118E58[];
extern void func_8010AE7C(void);
extern s32 func_8010AEB0(void);
extern void func_8010A990(void);
extern s32 func_8011133C(s32);
extern void func_80111220(s32, void (*)(void));

// Psy-Q LIBGPU sys.obj internal, same code as main's LIBGPU_SYS_2114: runs a GPU command now or queues it in the 64-entry command queue.
s32 func_8010A6E0(s32 (*exec)(u32 *, u32), u32 *param, s32 n, u32 mode) {
    s32 i;
    GEnv *s;

    func_8010AE7C();
    while (((D_80116570 + 1) & 0x3F) == D_80116574) {
        if (func_8010AEB0()) {
            return -1;
        }
        func_8010A990();
    }
    D_80116578 = func_8011133C(0);
    s = &D_80116448;
    s->unk8 = 1;
    if (s->intr == 0 ||
        (D_80116570 == D_80116574 && !(*D_8011655C & 0x1000000) && s->unkC == 0)) {
        while (!(*D_80116550 & 0x4000000)) {
        }
        exec(param, mode);
        func_8011133C(D_80116578);
        return 0;
    }
    func_80111220(2, func_8010A990);
    if (n) {
        for (i = 0; i < n / 4; i++) {
            volatile u32 *d = D_80118E58[D_80116570].param;
            d[i] = param[i];
        }
        D_80118E58[D_80116570].param_p = D_80118E58[D_80116570].param;
    } else {
        D_80118E58[D_80116570].param_p = param;
    }
    D_80118E58[D_80116570].mode = mode;
    D_80118E58[D_80116570].exec = exec;
    D_80116570 = (D_80116570 + 1) & 0x3F;
    func_8011133C(D_80116578);
    func_8010A990();
    return (D_80116570 - D_80116574) & 0x3F;
}
