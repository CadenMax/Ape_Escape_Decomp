#include "ctx.h"

typedef struct {
    short x;
    short y;
    short width;
    short height;
} Rect;

extern Rect D_801389B0_clearRect; // {0, 0, 384, 512}: both display buffers
extern void Gfx_InitBuffers_8005D00C(void);
extern void func_80028370(int);
extern void func_80028870(Rect *, int, int, int);
extern void func_800286EC(int);

// Run first by LevelSelect_Main_8013606C: ResetGraph(1), clear VRAM (0,0)-(384,512) to
// black with ClearImage, then DrawSync(0). (SDK names from psyq_names.json.)
int LevelSelect_ClearScreen_80136000(void)
{
    Rect rectangle = D_801389B0_clearRect;

    Gfx_InitBuffers_8005D00C();
    func_80028370(1);
    func_80028870(&rectangle, 0, 0, 0);
    func_800286EC(0);
    return 0;
}
