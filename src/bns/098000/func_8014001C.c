#include "ctx.h"
#include "zako.h"

typedef struct SubObj {
    u8 unk0[4];
    u16 unk4;
} SubObj;

extern s32 D_80140D50;
extern void func_8013FF58(void);

void func_8014001C(Zako *arg0) {
    if (D_80140D50 != 0) {
        func_8013FF58();
        arg0->anim = 1;
        D_80140D50 = 0;
        arg0->animFrame = ((SubObj *)arg0->animTable)->unk4;
    }
}
