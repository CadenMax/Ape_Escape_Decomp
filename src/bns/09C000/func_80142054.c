#include "ctx.h"

typedef struct {
    short field0;
    short state;
    short field4;
    short counter;
    unsigned char pad8[4];
    short index;
    short angle;
} Task;

typedef struct {
    unsigned char pad0[0x1C];
    void *matrix;
} Entry;

extern Entry *D_800B4E24;
extern void func_8002FCE0(SVECTOR *, void *);

int func_80142054(Task *task)
{
    SVECTOR rotation;

    if (task->index >= 0) {
        task->state = 0;
        task->counter = 0;
        rotation.vy = 0;
        rotation.vx = 0;
        rotation.vz = -task->angle * 4096 / 360;
        func_8002FCE0(&rotation, D_800B4E24[task->index].matrix);
    } else {
        task->state = 4;
    }
    return 0;
}
