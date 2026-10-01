#include "ctx.h"
#include "roommodel.h"

typedef struct {
    short field0;
    short state;
    short field4;
    short counter;
    unsigned char pad8[4];
    short index;
    short angle;
} Task;

extern RoomModel *D_800B4E24_roomModels;
extern void func_8002FCE0(SVECTOR *, void *);

int Gimmick_SwingPushInit_80142054(Task *task)
{
    SVECTOR rotation;

    if (task->index >= 0) {
        task->state = 0;
        task->counter = 0;
        rotation.vy = 0;
        rotation.vx = 0;
        rotation.vz = -task->angle * 4096 / 360;
        func_8002FCE0(&rotation, (MATRIX *)D_800B4E24_roomModels[task->index].mtx);
    } else {
        task->state = 4;
    }
    return 0;
}
