#include "ctx.h"
#include "libgpu.h"

// A racer's render record, 0x34 bytes (D_80173980_racerRender), filled each frame and
// drawn by Ski_DrawRacer_8011028C; only the position is read here.
typedef struct {
    s32 x;                              // racer x
    s32 z;                              // racer z
    u8 pad8[0x2C];
} Obj;

extern u16 D_801403F8_raceFlags;
extern s16 D_801403D0_bufIdx;
extern s16 D_80140460_modelPrimWords;
extern u8 *D_80140464_modelPrimCursor;
extern s16 D_80140378_racerCount;
extern s16 D_80140380_player1Char;
extern u32 *D_801403A4_curOt;
extern u8 D_8016F980_modelPrimBufs[];

// Split screen: the second view's model packets start this far into the frame's 0x2000-byte buffer.
#define MODEL_PRIM_VIEW_BYTES 0x1000
extern s16 D_80179D58_gridOrder[];
extern Obj D_80173980_racerRender[];
extern void *D_80173D88_racerPoses[];
extern SVECTOR D_8016F298_racerPointHistory[][8][4];
extern u32 D_80144E98_modelOts[][2][0x40];
// The course-map dots, TILEs (see Ski_InitRaceHud_80102018).
extern TILE D_80142B28_courseMapDots[][5];
extern u16 D_801403BA_courseMapCenterX __attribute__((section(".data")));
extern u16 D_801403BC_courseMapCenterY __attribute__((section(".data")));
extern void Ski_DrawRacer_8011028C(Obj *, s16, SVECTOR (*)[4], u32 *, s16, void *);
extern void AddPrim(u32 *, void *);

// Draws every racer for one view (Ski_DrawRacer_8011028C per racer) and, in view 0 when raceFlags & 0x140 (a race, or a replay with the HUD shown),
// places each racer's map dot (red for player 1, green for the others). Ski_RaceLoop calls it once per view (views 0
// and 1 in split screen), and it calls Ski_DrawRacer once for each of the racerCount racers.
void Ski_DrawRacers_80115D3C(s32 arg0, s16 view) {
    s16 i;
    s16 id;
    s16 x;

    // the same code as Ski_ResetModelPrims_80117240
    if (!(D_801403F8_raceFlags & 0x400)) {
        D_80140460_modelPrimWords = 0;
        D_80140464_modelPrimCursor = D_8016F980_modelPrimBufs + (D_801403D0_bufIdx << 13);
    } else {
        D_80140460_modelPrimWords = 0x400;
        D_80140464_modelPrimCursor = D_8016F980_modelPrimBufs + (D_801403D0_bufIdx << 13);

        if (view) {
            D_80140464_modelPrimCursor += MODEL_PRIM_VIEW_BYTES;
        }
    }

    for (i = 0; i < D_80140378_racerCount; i++) {
        if (!(D_801403F8_raceFlags & 0x400)) {
            x = i;
            id = i;
        } else {
            id = D_80179D58_gridOrder[i];
            x = D_80179D58_gridOrder[i + view * 2];
        }

        Ski_DrawRacer_8011028C(&D_80173980_racerRender[id], id, D_8016F298_racerPointHistory[x], D_80144E98_modelOts[x][D_801403D0_bufIdx], view,
                               D_80173D88_racerPoses[id]);

        if ((D_801403F8_raceFlags & 0x140) && view == 0) {
            if (id == D_80140380_player1Char) {
                (D_80142B28_courseMapDots[D_801403D0_bufIdx] + id)->r0 = 0xFF;
                (D_80142B28_courseMapDots[D_801403D0_bufIdx] + id)->g0 = 0;
                (D_80142B28_courseMapDots[D_801403D0_bufIdx] + id)->b0 = 0;
            } else {
                (D_80142B28_courseMapDots[D_801403D0_bufIdx] + id)->r0 = 0;
                (D_80142B28_courseMapDots[D_801403D0_bufIdx] + id)->g0 = 0xFF;
                (D_80142B28_courseMapDots[D_801403D0_bufIdx] + id)->b0 = 0;
            }

            D_80142B28_courseMapDots[D_801403D0_bufIdx][id].x0 = D_801403BA_courseMapCenterX + ((D_80173980_racerRender[id].x * 3) >> 20) - 1;
            D_80142B28_courseMapDots[D_801403D0_bufIdx][id].y0 = D_801403BC_courseMapCenterY - ((D_80173980_racerRender[id].z * 3) >> 20) - 1;
            AddPrim(D_801403A4_curOt + 0x43E, &D_80142B28_courseMapDots[D_801403D0_bufIdx][id]);
        }
    }
}
