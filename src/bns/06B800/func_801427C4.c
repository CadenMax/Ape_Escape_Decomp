typedef struct {
    short field0;
    short state;
    short field4;
    short counter;
    short field8;
    short limit;
} CounterState;

int func_801427C4(CounterState *object)
{
    if (object->state != 0) {
        if (object->state == 1) {
            object->counter++;
            if (object->counter > object->limit) {
                object->state = 0;
                object->counter = 0;
            }
        }
    }
    return 0;
}
