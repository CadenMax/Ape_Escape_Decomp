#include "ctx.h"
#include "sound.h"

typedef struct SoundEntry {
    s16 bank;                           // SoundState.bank index (0 common, 1 stage BGM bank, 2 stage SEs)
    s16 prog;                           // SE program in the bank (Snd_PlaySE prog); the Sound Test prints it as "B"
    s16 key;                            // SE key within the program (Snd_PlaySE key); the Sound Test prints it as "No"
    s16 handle;                         // result of the last play (SndSeq slot, -1 = failed)
} SoundEntry;

extern SoundEntry D_800B2DC8_seTable[];
extern SoundState D_800BF730_sound;
extern u8 D_800A630C_strSndErrorOn[];

extern s32 Sound_PlayedThisFrame_80088680(s16);
extern s32 Sound_MarkPlayedThisFrame_800886D4(s32, s16, s32);
extern s16 Snd_PlaySE_800A3238(s32, s32, s32);
extern void func_800A3800(void *, s32, s32, s32);

// Starts sound effect `id` from the SE table D_800B2DC8_seTable and returns the voice
// it got (or -1 / 0 when it cannot play). Evidence: the Sound Test
// (bns.00B800) passes the selected "SE [n]" straight to this and prints the
// result as "V[n]". Menus call it on every cursor move / confirm / cancel.
s32 Sound_PlaySE_800878D0(s32 id) {
    s16 *tbl;
    SoundEntry *base;
    SoundEntry *p;
    s16 idx;
    s16 temp;

    tbl = D_800BF730_sound.bank;
    base = D_800B2DC8_seTable;
    p = &base[id];
    if (tbl[p->bank] < 0) {
        return -1;
    }
    idx = id;
    if (Sound_PlayedThisFrame_80088680(idx) != 0) {
        return 0;
    }
    if (Sound_MarkPlayedThisFrame_800886D4(0, idx, 0) == 0) {
        return 0;
    }
    temp = Snd_PlaySE_800A3238(tbl[p->bank], p->prog, p->key);
    p->handle = temp;
    if (temp < 0) {
        func_800A3800(D_800A630C_strSndErrorOn, id, p->prog, p->key);
    }
    return p->handle;
}
