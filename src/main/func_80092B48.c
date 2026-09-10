#include "ctx.h"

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

typedef struct {
    unsigned char pad0[0x1C];
    MATRIX *matrix;
} Entry;

extern Entry *D_800B4E24;
extern MATRIX *func_8002FCE0(SVECTOR *, MATRIX *);

int func_80092B48(Task *task)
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
        func_8002FCE0(&rotation, D_800B4E24[task->index].matrix);
    }
    return 0;
}
