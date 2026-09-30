#include "ctx.h"
#include "sound.h"

typedef struct {
    u8 pad0[0x20];
    s32 unk20;
} UnkE1930;

typedef struct {
    s32 unk0;
    UnkE1930 *unk4;
    s32 unk8;
} UnkE1240;

typedef struct {
    u8 pad0[0xE];
    u8 unkE;
} UnkB4EA0;

extern SndVoice D_800E08B0[];
extern SndSeq D_800F5B80[];
extern UnkE1240 D_800E1240[];
extern UnkE1930 *D_800E1930;
extern UnkB4EA0 *D_800B4EA0;
extern u8 *D_800E1934;

extern s16 Snd_VoiceSpuVolume_800A0B44(s32, s32);

void Snd_UpdateVoiceVolume_800A09E0(u16 arg0) {
    SndSeq *f;
    SndVoice *base;
    SndVoice *e;
    s32 off;

    f = D_800F5B80;
    base = D_800E08B0;
    e = &base[arg0];
    f += e->seq;
    if (e->isSE != 0) {
        D_800E1930 = D_800E1240[f->bank].unk4;
        D_800B4EA0 = (UnkB4EA0 *)((u8 *)D_800E1240[f->bank].unk4 + D_800E1930->unk20 + (e->midiCh * 16 + 16));
    } else {
        D_800B4EA0 = (UnkB4EA0 *)(f->data + (e->midiCh * 16 + 16));
    }
    D_800E08B0[arg0].volChan = D_800B4EA0->unkE;
    off = arg0 * 16;
    *(s16 *)(D_800E1934 + off) = Snd_VoiceSpuVolume_800A0B44(arg0, 0);
    *(s16 *)(D_800E1934 + off + 2) = Snd_VoiceSpuVolume_800A0B44(arg0, 1);
}
