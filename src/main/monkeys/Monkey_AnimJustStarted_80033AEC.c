#include "ctx.h"
#include "monkey.h"

extern Monkey *D_800B4DC8_curMonkey;
extern int Monkey_AnimId_80032EA4(void);

typedef struct {
    unsigned short a;
    unsigned short pad[3];
} Entry;

int Monkey_AnimJustStarted_80033AEC(void) {
    Monkey *base;
    Entry *arr;
    int idx;

    idx = Monkey_AnimId_80032EA4();
    base = D_800B4DC8_curMonkey;
    arr = base->animTable;
    return base->animFrame == arr[idx].a + 1;
}
