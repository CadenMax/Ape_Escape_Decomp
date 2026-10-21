#include "ctx.h"
#include "sound.h"
#include "game.h"

typedef struct {
    s16 handle;                         // bank handle (Snd_OpenBank result)
} UnkHandle;

typedef struct Overlay {
    s32 unk0;
    s32 unk4;                           // nonzero: Sound_LoadBank(2) also opens stageBankHdr / stageBankSamples
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 bgmBankHdr;                     // "SShd" header of the bank opened into SoundState.bank[1] (D_800BF732_soundBgmBank, the bank Sound_OpenBGM opens bgmSeq on); file offset, relocated at load
    s32 stageBankHdr;                   // "SShd" header of the second bank, opened into SoundState.bank[2] (D_800BF734_soundStageBank) only when +4 is nonzero; relocated at load
    s32 bgmSeq;                         // "SSsq" BGM sequence data (Snd_OpenSeq checks the magic at +0xC), copied to Game.bgmSeq; relocated at load
    s32 bgmBankSamples;                 // sample data for bgmBankHdr (first Snd_OpenBank arg, DMA'd to SPU 0x41810); relocated at load
    s32 stageBankSamples;               // sample data for stageBankHdr (DMA'd to SPU 0x69010); relocated at load
} Overlay;

extern SoundState D_800BF730_sound;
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
extern void VSync(s32);
extern void Sound_OpenBGM_80087460(void);
extern void Sound_StartBGM_80087534(void);

// Bank 1: opens the bank with samples at 0x80154000 and header at 0x80100000 (SPU 0x1010) into
// D_800BF730_sound+0. Bank 3: samples at 0x80154000, header at 0x80146000 (SPU 0x41810) into +4, and sets
// reverb type 4, depth 10/10. Both then apply the effects volume (+0x10). Bank 2: stops all SEs, relocates
// the file at 0x80146000, opens its banks (handles at +2, and +4 when the file's +4 is nonzero), opens the
// BGM sequence and starts it unless the load room is 0x35/0x18/0x48/0x57/0x4E.
s32 Sound_LoadBank_80086D84(s32 bank) {
    s16 handle;
    Overlay *ov;

    if (bank == 1) {
        handle = Snd_OpenBank_800A1B3C(0x80154000, 0x80100000, 0x1010);

        while (Snd_IsDmaBusy_800A1D88() != 0) {
        }

        D_800BF730_sound.bank[0] = handle;

        if (handle >= 0) {
            Snd_SetBankSEVolume_800A2720(handle, D_800BF730_sound.seVol);
        }

        return 0;
    }

    if (bank == 3) {
        handle = Snd_OpenBank_800A1B3C(0x80154000, 0x80146000, 0x41810);

        while (Snd_IsDmaBusy_800A1D88() != 0) {
        }

        Snd_SetReverbType_800A2110(4);
        Snd_SetReverbDepth_800A21D4(10, 10);
        D_800BF730_sound.bank[2] = handle;

        if (handle >= 0) {
            Snd_SetBankSEVolume_800A2720(handle, D_800BF730_sound.seVol);
        }

        return 0;
    }

    if (bank == 2) {
        Sound_StopAllSE_800A350C(1);
        VSync(0);
        ov = (Overlay *)0x80146000;
        D_800BF730_sound.bank[1] = -1;
        D_800BF730_sound.bank[2] = -1;
        D_800BF730_sound.bgmSeq = -1;
        D_800BF730_sound.startedBgmSeq = -1;
        D_800EC410_game.soundFile = ov;
        ov->bgmBankHdr += (s32)ov;
        ov->stageBankHdr += (s32)ov;
        ov->bgmSeq += (s32)ov;
        ov->bgmBankSamples += (s32)ov;
        ov->stageBankSamples += (s32)ov;
        D_800EC410_game.bgmSeq = ov->bgmSeq;
        handle = Snd_OpenBank_800A1B3C(ov->bgmBankSamples, ov->bgmBankHdr, 0x41810);

        while (Snd_IsDmaBusy_800A1D88() != 0) {
        }

        D_800BF732_soundBgmBank.handle = handle;

        if (((Overlay *)D_800EC410_game.soundFile)->unk4 != 0) {
            handle = Snd_OpenBank_800A1B3C(((Overlay *)D_800EC410_game.soundFile)->stageBankSamples, ((Overlay *)D_800EC410_game.soundFile)->stageBankHdr, 0x69010);

            while (Snd_IsDmaBusy_800A1D88() != 0) {
            }

            D_800BF734_soundStageBank.handle = handle;
        }

        if (D_800BF730_sound.bank[2] >= 0) {
            Snd_SetBankSEVolume_800A2720(D_800BF730_sound.bank[2], D_800BF730_sound.seVol);
        }

        Sound_OpenBGM_80087460();

        if (D_800E3974_cdLoadRoom != 0x35 && D_800E3974_cdLoadRoom != 0x18 && D_800E3974_cdLoadRoom != 0x48 && D_800E3974_cdLoadRoom != 0x57 && D_800E3974_cdLoadRoom != 0x4E) {
            Sound_StartBGM_80087534();
        }
    }

    return 0;
}
