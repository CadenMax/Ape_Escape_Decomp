#include "ctx.h"

extern u8 D_801001A8_debugTextVtable[];

typedef struct Struct8010709C {
    u8 unk0[0x5044];
    u8 *unk5044;
} Struct8010709C;

Struct8010709C *Banana_DebugTextCreate_8010709C(Struct8010709C *arg0) {
    arg0->unk5044 = D_801001A8_debugTextVtable;
    return arg0;
}
