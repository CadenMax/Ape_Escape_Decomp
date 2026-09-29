#include "ctx.h"

typedef struct Entity {
    /* 0x00 */ u8 pad00[0x18];
    /* 0x18 */ u16 unk18;
    /* 0x1A */ u8 pad1A[0x18];
    /* 0x32 */ s16 unk32;
    /* 0x34 */ u8 pad34[4];
} Entity; /* size = 0x38 */

typedef struct Task {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ s16 unk02;
    /* 0x04 */ s16 unk04;
    /* 0x06 */ s16 unk06;
    /* 0x08 */ s16 unk08;
    /* 0x0A */ s16 unk0A;
    /* 0x0C */ s16 unk0C;
    /* 0x0E */ s16 unk0E;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ s16 unk12;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 unk16;
} Task;

typedef struct Blk {
    /* 0x0000 */ u8 pad[0x8214];
    /* 0x8214 */ Entity *p;
} Blk;

extern Blk D_800EC410;
extern void Sound_PlaySE_800878D0(s32 arg0, Task *arg1);

s32 func_8013E4A8(Task *arg0) {
    Entity *ent;

    ent = D_800EC410.p + arg0->unk04;
    if (arg0->unk02 == 1) {
        if (ent->unk32 >= (s32)(arg0->unk0C * 2)) {
            ent->unk18 = (ent->unk18 & 0xFFF0) | 1;
            arg0->unk02 = 2;
        }
        if (ent->unk32 == (s32)(arg0->unk16 * 2)) {
            Sound_PlaySE_800878D0(0x2A, arg0);
        }
    }
    return 0;
}
