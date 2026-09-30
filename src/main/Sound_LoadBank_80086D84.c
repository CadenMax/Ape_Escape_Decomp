#include "ctx.h"
#include "game.h"

typedef struct {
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
} Unk800BF730;

typedef struct {
    s16 unk0;
} UnkHandle;

typedef struct Overlay {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
} Overlay;

extern Unk800BF730 D_800BF730_sound;
extern UnkHandle D_800BF732_soundBgmBank;
extern UnkHandle D_800BF734_soundStageBank;
extern Game D_800EC410_game;
extern s32 D_800E3974_cdLoadRoom;

extern s16 Snd_OpenBank_800A1B3C(s32, s32, s32);
extern s16 Snd_IsDmaBusy_800A1D88(void);
extern void Snd_SetReverbType_800A2110(s32);
extern void Snd_SetReverbDepth_800A21D4(s32, s32);
extern void Sound_StopAllSE_800A350C(s32);
extern void Snd_SetBankSEVolume_800A2720(s16, s16);
extern void func_8002E540(s32);
extern void Sound_OpenBGM_80087460(void);
extern void Sound_StartBGM_80087534(void);

// Transfers sound bank `bank` from the buffer at 0x80154000 and records its
// handle (+0 for bank 1, +4 for bank 3 in D_800BF730_sound), then applies the
// effects volume (+0x10).
s32 Sound_LoadBank_80086D84(s32 bank) {
    s16 handle;
    Overlay *ov;

    if (bank == 1) {
        handle = Snd_OpenBank_800A1B3C(0x80154000, 0x80100000, 0x1010);
        while (Snd_IsDmaBusy_800A1D88() != 0) {
        }
        D_800BF730_sound.unk0 = handle;
        if (handle >= 0) {
            Snd_SetBankSEVolume_800A2720(handle, D_800BF730_sound.unk10);
        }
        return 0;
    }
    if (bank == 3) {
        handle = Snd_OpenBank_800A1B3C(0x80154000, 0x80146000, 0x41810);
        while (Snd_IsDmaBusy_800A1D88() != 0) {
        }
        Snd_SetReverbType_800A2110(4);
        Snd_SetReverbDepth_800A21D4(10, 10);
        D_800BF730_sound.unk4 = handle;
        if (handle >= 0) {
            Snd_SetBankSEVolume_800A2720(handle, D_800BF730_sound.unk10);
        }
        return 0;
    }
    if (bank == 2) {
        Sound_StopAllSE_800A350C(1);
        func_8002E540(0);
        ov = (Overlay *)0x80146000;
        D_800BF730_sound.unk2 = -1;
        D_800BF730_sound.unk4 = -1;
        D_800BF730_sound.unk6 = -1;
        D_800BF730_sound.unk16 = -1;
        D_800EC410_game.soundFile = ov;
        ov->unk14 += (s32)ov;
        ov->unk18 += (s32)ov;
        ov->unk1C += (s32)ov;
        ov->unk20 += (s32)ov;
        ov->unk24 += (s32)ov;
        D_800EC410_game.bgmSeq = ov->unk1C;
        handle = Snd_OpenBank_800A1B3C(ov->unk20, ov->unk14, 0x41810);
        while (Snd_IsDmaBusy_800A1D88() != 0) {
        }
        D_800BF732_soundBgmBank.unk0 = handle;
        if (((Overlay *)D_800EC410_game.soundFile)->unk4 != 0) {
            handle = Snd_OpenBank_800A1B3C(((Overlay *)D_800EC410_game.soundFile)->unk24, ((Overlay *)D_800EC410_game.soundFile)->unk18, 0x69010);
            while (Snd_IsDmaBusy_800A1D88() != 0) {
            }
            D_800BF734_soundStageBank.unk0 = handle;
        }
        if (D_800BF730_sound.unk4 >= 0) {
            Snd_SetBankSEVolume_800A2720(D_800BF730_sound.unk4, D_800BF730_sound.unk10);
        }
        Sound_OpenBGM_80087460();
        if (D_800E3974_cdLoadRoom != 0x35 && D_800E3974_cdLoadRoom != 0x18 && D_800E3974_cdLoadRoom != 0x48 && D_800E3974_cdLoadRoom != 0x57 && D_800E3974_cdLoadRoom != 0x4E) {
            Sound_StartBGM_80087534();
        }
    }
    return 0;
}
