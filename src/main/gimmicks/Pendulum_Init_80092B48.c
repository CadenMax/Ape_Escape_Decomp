#include "ctx.h"
#include "roommodel.h"

typedef struct {
    short field0;
    short state;
    short field4;
    short counter;
    short axis;
    short fieldA;
    short index;
    short angle;
} Task;

extern RoomModel *D_800B4E24_roomModels;
extern MATRIX *func_8002FCE0(SVECTOR *, MATRIX *);

int Pendulum_Init_80092B48(Task *task)
{
    SVECTOR rotation;
    task->state = 0;
    task->counter = 0;
    if (task->index >= 0) {
        rotation.vx = rotation.vy = rotation.vz = 0;
        if (task->axis == 0) {
            rotation.vx = -task->angle / 2;
        } else {
            rotation.vz = task->angle / 2;
        }
        func_8002FCE0(&rotation, (MATRIX *)D_800B4E24_roomModels[task->index].mtx);
    }
    return 0;
}
