#include "ctx.h"

typedef struct Unk80143D80 {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ u16 unk8;
} Unk80143D80;

// // Room 0x55's last table entry lies at 0x80144574, the last words of the module file.
s32 Gimmick_StateFromArgInit_80143D80(Unk80143D80 *arg0) {
    arg0->unk6 = 0;
    arg0->unk2 = arg0->unk8;
    return 0;
}
