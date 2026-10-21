#include "ctx.h"
#include "roommodel.h"

typedef struct {
    short type;                         // 0x00 Mechanism.type
    short state;
    short roomObj;                      // 0x04 Mechanism.roomObj
    short timer;                        // frame counter (see Mechanism_SwingHitUpdate_801420E8)
    unsigned char pad8[4];
    short model;                        // D_800B4E24_roomModels index; < 0 = state 4
    short restAngle;                    // Z angle in degrees at rest
} Task;

extern RoomModel *D_800B4E24_roomModels;
extern void RotMatrixZYX(SVECTOR *, void *);

int Mechanism_SwingHitInit_80142054(Task *task)
{
    SVECTOR rotation;

    if (task->model >= 0) {
        task->state = 0;
        task->timer = 0;
        rotation.vy = 0;
        rotation.vx = 0;
        rotation.vz = -task->restAngle * 4096 / 360;
        RotMatrixZYX(&rotation, (MATRIX *)D_800B4E24_roomModels[task->model].rotOrMtx);
    } else {
        task->state = 4;
    }

    return 0;
}
