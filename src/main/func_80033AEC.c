#include "ctx.h"

extern unsigned char *D_800B4DC8_curMonkey;
extern int func_80032EA4(void);

typedef struct {
    unsigned short a;
    unsigned short pad[3];
} Entry;

int func_80033AEC(void) {
    unsigned char *base;
    Entry *arr;
    int idx;

    idx = func_80032EA4();
    base = D_800B4DC8_curMonkey;
    arr = *(Entry **)(base + 0x16C);
    return *(unsigned short *)(base + 0x5C) == arr[idx].a + 1;
}
