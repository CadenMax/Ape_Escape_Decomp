#include "ctx.h"

typedef struct Struct80116440 {
    u8 unk00[0x18];
    s32 (*cwc)(void *);                 // LIBGPU sys.o _cwc (GPU jump table +0x18)
    s32 (*drs)(void *, void *);         // LIBGPU sys.o _drs (GPU jump table +0x1C)
    s32 (*dws)(void *, void *);         // LIBGPU sys.o _dws (GPU jump table +0x20)
} Struct80116440;

extern Struct80116440 *D_80116440_gpuJtbPtr;
extern u8 D_8011644A_gpuDebugLevel;
extern void (*D_80116444_gpuPrintf)(void *, s32);
extern volatile u32 *D_8011654C_gpuData;
extern volatile u32 *D_80116550_gpuStatus;
extern volatile u32 *D_8011655C_gpuDmaChcr;
extern s32 D_80116584_gpuTimeout;
extern volatile s32 D_80116588_gpuTimeoutCount;
extern u32 D_801164E0_com[];
extern char D_801004A8_loadImage2Str[];
extern char D_801003CC_storeImageStr[];
extern char D_801003D8_moveImageStr[];
extern char D_80100414_drawOTagFmt[];
extern void LibGpu_checkRECT_801088D4(char *, void *);
extern s32 func_80110F90(s32);
extern s32 LibGpu_get_alarm_8010AEB0(void);
extern void func_80111220(s32, void (*)(void));
extern void func_8010A990(void);
void LibGpu_GPU_dummy_8010B4AC(void);

typedef struct {
    s16 x, y, w, h;
} RECT16;
extern void LibGpu_GPU_dummy_8010B4AC(void);
static inline void set_alarm(void)
{
    D_80116584_gpuTimeout = func_80110F90(-1) + 0xF0;
    D_80116588_gpuTimeoutCount = 0;
}

s32 MoveImage2_8010B26C(RECT16 *rect, s32 x, s32 y)
{
    LibGpu_checkRECT_801088D4(D_801003D8_moveImageStr, rect);
    set_alarm();
    while ((*D_8011655C_gpuDmaChcr & 0x1000000) || !(*D_80116550_gpuStatus & 0x4000000)) {
        if (LibGpu_get_alarm_8010AEB0()) {
            return -1;
        }
    }
    func_80111220(2, LibGpu_GPU_dummy_8010B4AC);
    if (rect->w == 0 || rect->h == 0) {
        return -1;
    }
    D_801164E0_com[2] = *(u32 *)&rect->x;
    D_801164E0_com[3] = (y << 16) | (x & 0xFFFF);
    D_801164E0_com[4] = *(u32 *)&rect->w;
    D_80116440_gpuJtbPtr->cwc(D_801164E0_com);
    return 0;
}
