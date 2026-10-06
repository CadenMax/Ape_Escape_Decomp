#include "ctx.h"

typedef struct {
    short x;
    short y;
    short width;
    short height;
} Rect;

extern Rect D_801389B0_clearRect; // {0, 0, 384, 512}: both display buffers
extern void Gfx_InitBuffers_8005D00C(void);
extern void ResetGraph(int);
extern void ClearImage(Rect *, int, int, int);
extern void DrawSync(int);

// Run first by LevelSelect_Main_8013606C: ResetGraph(1), clear VRAM (0,0)-(384,512) to
// black with ClearImage, then DrawSync(0). (SDK names from psyq_names.json.)
int LevelSelect_ClearScreen_80136000(void)
{
    Rect rectangle = D_801389B0_clearRect;

    Gfx_InitBuffers_8005D00C();
    ResetGraph(1);
    ClearImage(&rectangle, 0, 0, 0);
    DrawSync(0);
    return 0;
}
