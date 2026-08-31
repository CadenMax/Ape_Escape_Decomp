#include "ctx.h"

typedef struct Entity {
    /* 0x00 */ u16 unk00;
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
    /* 0x18 */ u16 unk18;
    /* 0x1A */ s16 unk1A;
    /* 0x1C */ s16 unk1C;
    /* 0x1E */ s16 unk1E;
    /* 0x20 */ s16 unk20;
    /* 0x22 */ s16 unk22;
    /* 0x24 */ u16 unk24;
    /* 0x26 */ s16 unk26[9];
} Entity;

typedef struct AnimEntry {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ s16 unk02;
    /* 0x04 */ s16 unk04[10];
} AnimEntry;

typedef struct DispItem {
    /* 0x00 */ s16 unk00[8];
    /* 0x10 */ s16 unk10;
    /* 0x12 */ s16 unk12[7];
} DispItem;

typedef struct Cmd {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ s16 unk02;
    /* 0x04 */ s16 unk04;
    /* 0x06 */ s16 unk06;
    /* 0x08 */ s16 unk08;
    /* 0x0A */ u16 unk0A;
    /* 0x0C */ s16 unk0C;
    /* 0x0E */ u16 unk0E;
} Cmd;

typedef struct Work {
    /* 0x0000 */ u8 unk0000[0x8214];
    /* 0x8214 */ Entity *unk8214;
    /* 0x8218 */ u8 unk8218[0x10];
    /* 0x8228 */ AnimEntry *unk8228;
} Work;

extern Work D_800EC410;
extern DispItem *D_800B4E24;

s32 func_8013F330(Cmd *arg0) {
    Entity *ent;
    AnimEntry *anim;
    s32 idx;
    u16 val;

    ent = &D_800EC410.unk8214[arg0->unk04];
    ent->unk18 = (ent->unk18 & 0xFFF0) | 1;
    anim = &D_800EC410.unk8228[arg0->unk08];
    if (anim->unk02 == 0) {
        arg0->unk02 = 0;
        arg0->unk06 = 0;
        ent->unk24 = ent->unk00;
    } else {
        arg0->unk06 = 0;
        arg0->unk02 = 2;
        val = ent->unk00 + (arg0->unk0A * arg0->unk0E);
        idx = ent->unk0E;
        ent->unk00 = val;
        if (idx >= 0) {
            D_800B4E24[idx].unk10 = val;
        }
    }
    return 0;
}
