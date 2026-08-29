#include "ctx.h"

typedef struct Unk801408E4_Entry {
    /* 0x00 */ u16 unk0;
    /* 0x02 */ u16 unk2;
    /* 0x04 */ u16 unk4;
    /* 0x06 */ u8  unk6[0x32];
} Unk801408E4_Entry; /* size = 0x38 */

typedef struct Unk801408E4_Arg {
    /* 0x00 */ u8  unk0[0x4];
    /* 0x04 */ s16 unk4;
    /* 0x06 */ u8  unk6[0x8];
    /* 0x0E */ s16 unkE;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ s16 unk12;
} Unk801408E4_Arg;

typedef struct Unk800EC410 {
    /* 0x0000 */ u8 unk0[0x8214];
    /* 0x8214 */ Unk801408E4_Entry *unk8214;
} Unk800EC410;

extern Unk800EC410 D_800EC410;

s32 func_801408E4(Unk801408E4_Arg *arg0) {
    Unk801408E4_Entry *entry;

    entry = &D_800EC410.unk8214[arg0->unk4];
    arg0->unkE = entry->unk0;
    arg0->unk10 = entry->unk2;
    arg0->unk12 = entry->unk4;
    return 0;
}
