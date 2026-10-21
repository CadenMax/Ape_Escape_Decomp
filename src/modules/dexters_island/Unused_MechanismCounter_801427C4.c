typedef struct {
    short field0;
    short state;
    short field4;
    short counter;
    short field8;
    short limit;
} CounterState;

// Shaped like a mechanism update. In state 1 it counts unk6 up to unkA, then goes back to state 0. No pointer to it was found in the module or the main EXE.
int Unused_MechanismCounter_801427C4(CounterState *object)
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
