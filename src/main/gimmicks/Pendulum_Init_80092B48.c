#include "ctx.h"
#include "roommodel.h"

typedef struct {
    short type;                         // 0x00 SpawnEntry.type
    short state;
    short roomObj;                      // 0x04 SpawnEntry.roomObj
    short counter;
    short axis;
    short halfPeriod;                   // frames per swing from one side to the other
    short model;                        // room model swung (-1 = none)
    short angle;
} Task;

extern RoomModel *D_800B4E24_roomModels;
extern MATRIX *func_8002FCE0(SVECTOR *, MATRIX *);

int Pendulum_Init_80092B48(Task *task)
{
    SVECTOR rotation;
    task->state = 0;
    task->counter = 0;
    if (task->model >= 0) {
        rotation.vx = rotation.vy = rotation.vz = 0;
        if (task->axis == 0) {
            rotation.vx = -task->angle / 2;
        } else {
            rotation.vz = task->angle / 2;
        }
        func_8002FCE0(&rotation, (MATRIX *)D_800B4E24_roomModels[task->model].rotOrMtx);
    }
    return 0;
}
