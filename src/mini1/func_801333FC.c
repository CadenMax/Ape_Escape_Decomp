#include "ctx.h"

typedef struct Struct8017E4C0 {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} Struct8017E4C0;

typedef struct Struct8017DB30 {
    u16 unk0;
    u8 pad2[0x20];
    u16 unk22;
    u8 pad24[0x42];
} Struct8017DB30;

extern Struct8017E4C0 D_8017E4C0[];
extern Struct8017DB30 D_8017DB30[];

s32 func_801333FC(s16 arg0) {
    Struct8017DB30 *q;
    s16 i;

    if ((arg0 & 0xFF80) == 0) {
        if (D_8017E4C0[arg0].unk0 == 1) {
            for (i = 0; i < 0x18; i++) {
                q = &D_8017DB30[i];
                if (q->unk0 == 1 && q->unk22 == arg0) {
                    return -1;
                }
            }
            D_8017E4C0[arg0].unk0 = 0;
            D_8017E4C0[arg0].unk4 = 0;
            D_8017E4C0[arg0].unk8 = 0;
            return 0;
        }
    }
    return -1;
}
