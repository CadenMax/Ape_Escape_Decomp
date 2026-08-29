#include "ctx.h"

typedef struct SubThing {
    u8 unk00[0x18];
} SubThing;

typedef struct Unk8013DB34 {
    u8 unk00[0x60];
    SubThing unk60;
    void *unk78;
} Unk8013DB34;

extern void *D_801440C4;
extern void func_800702E4(void *, void *, int, int, SubThing *);

void func_8013DB34(Unk8013DB34 *arg0) {
    void *tmp = arg0->unk78;
    func_800702E4(tmp, &D_801440C4, 1, 0, &arg0->unk60);
}
