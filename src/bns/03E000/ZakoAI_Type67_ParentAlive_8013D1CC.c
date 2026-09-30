#include "ctx.h"

typedef struct Unk8013D1CC {
    u8 unk00[0x7E];
    u8 unk7E;
    u8 unk7F;
} Unk8013D1CC;

extern s32 ZakoAI_Type67_FindTwin_8013D130(Unk8013D1CC *arg0, s32 arg1, s32 arg2);

// A type-0x68 slot whose type-0x67 twin at the same home is still active is a reserve slot, so ZakoAI_Type67_Update kills it at init.
s32 ZakoAI_Type67_ParentAlive_8013D1CC(Unk8013D1CC *arg0) {
    if (arg0->unk7E == 0x68) {
        return ZakoAI_Type67_FindTwin_8013D130(arg0, 0x67, 1);
    }
    return 0;
}
