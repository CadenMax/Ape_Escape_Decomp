#include "ctx.h"

typedef struct {
    /* 0x00 */ s32 unk00;
    /* 0x04 */ s32 unk04;
    /* 0x08 */ s32 unk08;
    /* 0x0C */ s32 unk0C;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ struct UnkArg *unk1C;
    /* 0x20 */ s32 unk20;
    /* 0x24 */ s32 unk24;
} Unk800E3950;

typedef struct UnkArg {
    /* 0x00 */ u16 unk00;
    /* 0x02 */ u16 unk02;
    /* 0x04 */ s32 unk04;
} UnkArg;

extern Unk800E3950 D_800E3950_cd;
extern void Cd_Flush_80012964(s32);
extern void Cd_ReadFile_800112E4(u16, s32);

// Starts loading a caller-supplied list of {file id, destination} entries
// (e.g. a module's own assets); finish it by polling Load_Poll_800116C0.
s32 Load_StartList_80011194(UnkArg *arg0) {
    if (D_800E3950_cd.unk00 & 0x10000) {
        D_800E3950_cd.unk00 = 0x50000;
        Cd_Flush_80012964(0);
    }
    D_800E3950_cd.unk1C = arg0;
    D_800E3950_cd.unk20 = 0;
    D_800E3950_cd.unk24 = -1;
    Cd_ReadFile_800112E4(arg0->unk00, arg0->unk04);
    return 0;
}
