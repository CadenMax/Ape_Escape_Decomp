#include "ctx.h"
#include "sound.h"

typedef struct Unk8016F3F0 {
    /* 0x00 */ u8 pad0[0xE];
    /* 0x0E */ u8 unkE;
    /* 0x0F */ u8 padF[0x11];
    /* 0x20 */ s32 unk20;
} Unk8016F3F0;

typedef struct Unk8016ED00 {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ Unk8016F3F0 *unk4;
    /* 0x08 */ s32 unk8;
} Unk8016ED00;

extern SndVoice D_8016E370[];
extern SndSeq D_8016F3F8[];
extern Unk8016ED00 D_8016ED00[];
extern Unk8016F3F0 *D_8016F3F0;
extern u8 *D_8016F3F4;
extern Unk8016F3F0 *D_80170F4C;

extern s16 Snd_VoiceSpuVolume_80126704(s32, s32);

void Snd_UpdateVoiceVolume_801265A0(u8 arg0) {
    SndSeq *b;
    SndVoice *base;
    SndVoice *ent;
    s32 off;

    b = D_8016F3F8;
    base = D_8016E370;
    ent = &base[arg0];
    b += ent->seq;
    if (ent->isSE != 0) {
        D_8016F3F0 = D_8016ED00[b->bank].unk4;
        D_80170F4C = (Unk8016F3F0 *)((u8 *)D_8016ED00[b->bank].unk4 + D_8016F3F0->unk20 + (ent->midiCh * 0x10 + 0x10));
    } else {
        D_80170F4C = (Unk8016F3F0 *)((u8 *)b->data + (ent->midiCh * 0x10 + 0x10));
    }
    D_8016E370[arg0].volChan = D_80170F4C->unkE;
    off = arg0 * 0x10;
    *(s16 *)(D_8016F3F4 + off) = Snd_VoiceSpuVolume_80126704(arg0, 0);
    *(s16 *)(D_8016F3F4 + off + 2) = Snd_VoiceSpuVolume_80126704(arg0, 1);
}
