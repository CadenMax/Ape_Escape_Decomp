#include "ctx.h"
#include "game.h"

typedef struct Actor {
    u8 pad0[4];
    s16 unk4;
    u8 pad6[0x32 - 0x6];
    u8 unk32;
    u8 unk33;
    u8 pad34[4];
    s32 unk38;
    u8 pad3C[4];
    s32 unk40;
} Actor;

typedef struct SndEntry {
    /* 0x0 */ s16 unk0;
    /* 0x2 */ s16 unk2;
    /* 0x4 */ s16 unk4;
    /* 0x6 */ s16 unk6;
    /* 0x8 */ s16 unk8;
    /* 0xA */ s16 unkA;
    /* 0xC */ s16 unkC;
    /* 0xE */ s16 unkE;
} SndEntry;

typedef struct SndHeader {
    /* 0x0 */ u16 unk0;
    /* 0x2 */ u8 unk2;
    /* 0x3 */ u8 unk3;
    /* 0x4 */ u8 unk4;
    /* 0x5 */ u8 pad5[3];
    /* 0x8 */ SndEntry unk8[1];
} SndHeader;

typedef struct SndSlot {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s8 unkE;
    /* 0x0F */ s8 padF[0x18 - 0xF];
    /* 0x18 */ s16 unk18;
    /* 0x1A */ s16 unk1A;
    /* 0x1C */ s8 pad1C[4];
} SndSlot;

extern Game D_800EC410_game;
extern u8 D_801418F0_dripCount;
extern SndSlot D_801414F0_drips[];

extern s32 Ground_GetHeight_80043420(s32, s32, s32);

s32 Gimmick_DripsInit_8013D000(Actor *actor) {
    SndHeader *hdr;
    SndEntry *ent;
    s32 i;
    s16 tmp;

    D_801418F0_dripCount = 0;
    hdr = D_800EC410_game.soundHeader;
    ent = hdr->unk8;
    if ((hdr->unk0 != 0x452E) || (hdr->unk2 != 0x46)) {
        return 1;
    }
    D_801418F0_dripCount = hdr->unk4;
    if (D_801418F0_dripCount > 0x20) {
        D_801418F0_dripCount = 0x20;
    }
    for (i = 0; i < D_801418F0_dripCount; i++) {
        D_801414F0_drips[i].unkE = 0;
        tmp = ent[i].unk2;
        D_801414F0_drips[i].unk0 = tmp;
        D_801414F0_drips[i].unk8 = tmp;
        tmp = ent[i].unk4;
        D_801414F0_drips[i].unk2 = tmp;
        D_801414F0_drips[i].unkA = tmp;
        tmp = ent[i].unk6;
        D_801414F0_drips[i].unk4 = tmp;
        D_801414F0_drips[i].unkC = tmp;
        D_801414F0_drips[i].unk6 = Ground_GetHeight_80043420(ent[i].unk2, ent[i].unk4 + 0x200, ent[i].unk6);
        if (D_801414F0_drips[i].unk6 < ent[i].unk4) {
            D_801414F0_drips[i].unk6 = Ground_GetHeight_80043420(ent[i].unk2, ent[i].unk4 + 0x1000, ent[i].unk6);
        }
        D_801414F0_drips[i].unk18 = 1;
        D_801414F0_drips[i].unk1A = ent[i].unkA;
    }
    return 0;
}
