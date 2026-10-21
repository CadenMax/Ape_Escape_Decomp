#include "ctx.h"
#include "sound.h"

typedef struct {
    u16 x, y, z;
} Vec16_3;

typedef struct {
    s16 bank;                           // SoundState.bank index (0 common, 1 stage BGM bank, 2 stage SEs)
    s16 prog;                           // SE program in the bank (Snd_PlaySE prog); the Sound Test prints it as "B"
    s16 key;                            // SE key within the program (Snd_PlaySE key); the Sound Test prints it as "No"
    s16 handle;                         // result of the last play (SndSeq slot, -1 = failed)
} SoundEntry;

typedef struct {
    s16 volL;                           // left volume scale, 0x1000 = full
    s16 volR;                           // right volume scale
    s16 unk4;
    s16 unk6;
} Struct80087AF8;

extern SoundState D_800BF730_sound;
extern SoundEntry D_800B2DC8_seTable[];
extern u8 D_800A630C_strSndErrorOn[];

extern s32 Sound_CalcPosVolume_80087D64(Vec16_3 *, s32, Struct80087AF8 *);
extern s32 Sound_PlayedThisFrame_80088680(s16);
extern s32 Sound_MarkPlayedThisFrame_800886D4(s32, s16, Struct80087AF8 *);
extern s16 Snd_PlaySEEx_800A3298(s16, s16, s16, s16, s32, s32);
extern void printf(u8 *, s32, s16, s16);

// Positional Sound_PlaySE: plays sound `se` only if position `pos` is within
// hearing range (Sound_CalcPosVolume_80087D64, range 0x2000), with the volume / pan that gives.
// Returns 0, or -1 when the SE's bank is not loaded; the handle goes only into the SE table entry.
s32 Sound_PlaySEAt_80087AF8(s32 se, Vec16_3 *pos) {
    Struct80087AF8 vol;
    s16 *tbl;
    SoundEntry *base;
    SoundEntry *p;
    s16 idx;
    s16 handle;

    tbl = D_800BF730_sound.bank;
    base = D_800B2DC8_seTable;
    p = &base[se];
    if (tbl[p->bank] < 0) {
        return -1;
    }

    if (Sound_CalcPosVolume_80087D64(pos, 0x2000, &vol) != 0) {
        idx = se;
        if (Sound_PlayedThisFrame_80088680(idx) != 0) {
            return 0;
        }

        if (Sound_MarkPlayedThisFrame_800886D4(1, idx, &vol) == 0) {
            return 0;
        }

        handle = Snd_PlaySEEx_800A3298(tbl[p->bank], p->prog, p->key, vol.volL, vol.volR, 0x1000);
        p->handle = handle;
        if (handle < 0) {
            printf(D_800A630C_strSndErrorOn, se, p->prog, p->key);
        }
    }

    return 0;
}
