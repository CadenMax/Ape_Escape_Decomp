#include "ctx.h"
#include "sound.h"

typedef struct Elem {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 pad4[0xA];
    s8 unkE;
    u8 unkF;
} Elem;

typedef struct StructB {
    u8 unk0;
    u8 pad1[0xF];
    Elem unk10[1];
} StructB;

extern SndSeq D_8017EBB8[];
extern SndVoice D_8017DB30[];
extern StructB *D_80180708;
extern Elem *D_8018070C;

extern void Snd_UpdateVoiceVolume_801320C0(u8);
extern s16 Snd_StartFade_80132574(s16, s16, u16, s16);

s16 Snd_SetSeqVolume_80133C00(s16 arg0, s16 arg1) {
    SndSeq *a;
    SndVoice *c;
    s16 i;
    s16 ret;

    a = D_8017EBB8;
    if (arg0 < 0x18 && arg1 < 0x80) {
        a += arg0;
        if (a->loaded != 0) {
            D_80180708 = (StructB *)a->data;
            ret = D_80180708->unk0;
            D_80180708->unk0 = arg1;
            D_8018070C = (Elem *)(a->data + 0x10);
            for (i = 0; i < 0x10; i++) {
                D_8018070C->unkE = (D_8018070C->unk3 * arg1) >> 7;
                D_8018070C++;
            }
            for (i = 0; i < 0x18; i++) {
                c = &D_8017DB30[i];
                if (c->active == 1 && c->bank == a->bank && c->isSE == 0 && c->seq == arg0) {
                    Snd_UpdateVoiceVolume_801320C0(i);
                }
            }
        } else {
            ret = -1;
        }
    } else {
        ret = -1;
    }
    return ret;
}

s16 func_80133DAC(s16 arg0, u16 arg1, s16 arg2, s16 arg3) {
    SndSeq *a;
    s16 ret;

    a = D_8017EBB8;
    a += arg0;
    if (a->loaded != 0) {
        ret = Snd_StartFade_80132574(arg0, arg3, arg1, arg2);
    } else {
        ret = -1;
    }
    return ret;
}
