#include "ctx.h"
#include "ridecar.h"
#include "game.h"
#include "roomobj.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Arg0;

typedef struct {
    s16 unk0;
    s16 unk2;
} Pair;

extern Game D_800EC410_game;
extern Pair D_801434C8_boardSE;
extern Pair D_801434C0_rollSEA;
extern Pair D_801434C4_rollSEB;
extern Pair D_800B4E70;
extern s16 D_800EC2F8_playerFloorObj;
extern RideCar D_800E7940_rideCar;

extern s16 Sound_PlayLooped_800879B8(s32, s32);
extern s16 Sound_PlayLoopedTracked_80088590(s32, s32);
extern void Sound_StopSE_80088144(s32, s32);

s32 Gimmick_RideMountUpdate_801411E8(Arg0 *self) {
    RoomObj *e;
    s16 idx;
    s16 state;
    s16 timer;

    idx = self->unk4;
    state = self->unk2;
    e = D_800EC410_game.roomObjs + idx;

    if (state != 1) {
        if (state < 2) {
            if (state == 0) {
                if (D_800EC2F8_playerFloorObj == idx) {
                    D_800EC410_game.playerMode = 2;
                    e->flags = (e->flags & 0xFFF0) | 2;
                    self->unk2 = 1;
                    D_801434C8_boardSE.unk0 = Sound_PlayLooped_800879B8(0, 0xAC);
                    D_801434C8_boardSE.unk2 = 1;
                    D_801434C0_rollSEA.unk0 = Sound_PlayLoopedTracked_80088590(0, 0x50AD);
                    D_801434C0_rollSEA.unk2 = 1;
                    D_801434C4_rollSEB.unk0 = Sound_PlayLoopedTracked_80088590(0, 0x50AE);
                    D_801434C4_rollSEB.unk2 = 1;
                    D_800B4E70.unk0 = 0x1000;
                    D_800B4E70.unk2 = 0x1000;
                    D_800E7940_rideCar.prevDist = 0;
                    D_800E7940_rideCar.dist = 0;
                    self->unk6 = 0;
                }
            }
        }
    } else {
        timer = self->unk6 + 1;
        self->unk6 = timer;
        if (timer >= 0x21) {
            Sound_StopSE_80088144(0xAC, D_801434C8_boardSE.unk0);
            D_801434C8_boardSE.unk2 = 0;
            D_801434C8_boardSE.unk0 = -1;
            self->unk2 = 2;
        }
    }
    return 0;
}
