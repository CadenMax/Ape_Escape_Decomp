#include "ctx.h"

typedef struct {
    u16 x, y, z;
} Vec16_3;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} SoundEntry;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Struct80087AF8;

extern s16 D_800BF730_sound[];
extern SoundEntry D_800B2DC8_seTable[];
extern u8 D_800A630C[];

extern s32 Sound_CalcPosVolume_80087D64(Vec16_3 *, s32, Struct80087AF8 *);
extern s32 Sound_PlayedThisFrame_80088680(s16);
extern s32 Sound_MarkPlayedThisFrame_800886D4(s32, s16, Struct80087AF8 *);
extern s16 Snd_PlaySEEx_800A3298(s16, s16, s16, s16, s32, s32);
extern void func_800A3800(u8 *, s32, s16, s16);

// Positional Sound_PlaySE: plays sound `arg0` only if position `arg1` is within
// hearing range (Sound_CalcPosVolume_80087D64, range 0x2000), with the volume / pan that gives.
s32 Sound_PlaySEAt_80087AF8(s32 arg0, Vec16_3 *arg1) {
    Struct80087AF8 sp18;
    s16 *tbl;
    SoundEntry *base;
    SoundEntry *p;
    s16 idx;
    s16 temp;

    tbl = D_800BF730_sound;
    base = D_800B2DC8_seTable;
    p = &base[arg0];
    if (tbl[p->unk0] < 0) {
        return -1;
    }
    if (Sound_CalcPosVolume_80087D64(arg1, 0x2000, &sp18) != 0) {
        idx = arg0;
        if (Sound_PlayedThisFrame_80088680(idx) != 0) {
            return 0;
        }
        if (Sound_MarkPlayedThisFrame_800886D4(1, idx, &sp18) == 0) {
            return 0;
        }
        temp = Snd_PlaySEEx_800A3298(tbl[p->unk0], p->unk2, p->unk4, sp18.unk0, sp18.unk2, 0x1000);
        p->unk6 = temp;
        if (temp < 0) {
            func_800A3800(D_800A630C, arg0, p->unk2, p->unk4);
        }
    }
    return 0;
}
