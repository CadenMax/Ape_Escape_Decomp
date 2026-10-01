#include "ctx.h"
#include "game.h"

typedef struct Unk800BF430 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    s32 unk18;
} Unk800BF430;

typedef struct Rec {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
} Rec;

typedef struct {
    Rec *unk0;
    s32 unk4;
} Tbl;

extern Unk800BF430 D_800BF430_soundLoops[];
extern Tbl D_800B2A70_roomSoundLoops[];
extern Game D_800EC410_game;
extern char D_800A62E0_strSndLoopGetErrorLoop[];
extern void Snd_StopSE_800A337C(s16);
extern void Sound_ReleaseLoopSlot_800882E4(s16, s16);
extern Unk800BF430 *Sound_AllocLoopSlot_800882A8(void);
extern s16 Sound_PlayLooped_800879B8(s32, s16);
extern void func_800A3800(char *, s32);
extern void Sound_ClearFrameSE_80088650(void);

s32 Sound_StartRoomLoops_80086618(void) {
    Unk800BF430 *e;
    Rec *tbl;
    s16 i;

    for (i = 0; i < 0x18; i++) {
        e = &D_800BF430_soundLoops[i];
        if ((s16)(e->unk0 & 0xF000) == 0x5000) {
            continue;
        }
        if (e->unk0 < 0) {
            continue;
        }
        if (e->unk2 >= 0) {
            Snd_StopSE_800A337C(e->unk2);
        }
        if ((s16)(e->unk0 & 0xF000) == 0x7000) {
            e->unk0 = -1;
            e->unk2 = -1;
            e->unk12 = 0;
            e->unk14 = -1;
            e->unk16 = 0;
        } else {
            Sound_ReleaseLoopSlot_800882E4(e->unk0, e->unk2);
        }
    }
    tbl = D_800B2A70_roomSoundLoops[D_800EC410_game.room].unk0;
    if (tbl == 0) {
        return 0;
    }
    for (i = 0; tbl[i].unk0 >= 0; i++) {
        tbl[i].unk0 |= tbl[i].unk2;
        e = Sound_AllocLoopSlot_800882A8();
        if (e == 0) {
            func_800A3800(D_800A62E0_strSndLoopGetErrorLoop, tbl[i].unk0);
            continue;
        }
        e->unk2 = Sound_PlayLooped_800879B8(1, tbl[i].unk0);
        e->unk0 = tbl[i].unk0;
        e->unk4 = tbl[i].unk4;
        e->unk6 = tbl[i].unk6;
        e->unk8 = tbl[i].unk8;
        e->unkA = tbl[i].unkA;
        e->unkC = tbl[i].unkC;
        e->unkE = tbl[i].unkE;
        e->unk10 = tbl[i].unkA;
        e->unk18 = 0;
        if (e->unk2 >= 0) {
            e->unk12 = 1;
        } else {
            e->unk12 = 0;
        }
    }
    Sound_ClearFrameSE_80088650();
    return 0;
}
