#include "ctx.h"

typedef struct Entity2 {
    char unk00[0x32];
    u8 unk32;
    char unk33[0x40 - 0x33];
    s32 unk40;
    char unk44[0x48 - 0x44];
    s32 unk48;
    char unk4C[0x70 - 0x4C];
    s32 unk70;
    s32 unk74;
} Entity2;

extern s32 func_80047380(void *arg0);

void func_80047674(Entity2 *arg0) {
    func_80047380(arg0);
    arg0->unk32 = 0x18;
    arg0->unk70 = arg0->unk40;
    arg0->unk74 = arg0->unk48;
}
