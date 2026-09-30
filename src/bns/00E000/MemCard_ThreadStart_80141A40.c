#include "ctx.h"

typedef struct Entry {
    u8 pad[0x94];
    s32 unk94;
    u8 pad2[0x28];
} Entry;

typedef struct Holder {
    s32 unk0;
    s32 unk4;
    s32 **unk8;
    s32 unkC;
    Entry *unk10;
} Holder;

extern s32 func_8002F220(void);
extern s32 func_8002F230(void);
extern s32 func_8002F240(s32, s32, s32);
extern s32 func_8002F250(void);

extern Holder *D_80141BA0;
extern s32 *D_80141BB0;
extern s32 **D_80141BB4;
extern s32 D_80141BB8;
extern s16 D_80141BBC;

s32 MemCard_ThreadStart_80141A40(s32 arg0) {
    Entry *p;
    s32 **temp_a0;
    s32 temp_s0;

    temp_s0 = func_8002F220();
    func_8002F230();
    D_80141BB8 = func_8002F240(arg0, 0x801EFFF0, temp_s0);
    func_8002F250();
    D_80141BBC = 1;
    p = (Entry *) ((s32) D_80141BA0->unk10 + (u16) D_80141BB8 * sizeof(Entry));
    p->unk94 = 0x404;
    temp_a0 = D_80141BA0->unk8;
    D_80141BB4 = temp_a0;
    D_80141BB0 = *temp_a0;
    return 0;
}
