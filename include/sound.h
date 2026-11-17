#ifndef SOUND_H
#define SOUND_H

#include "seids.h"

// The sound driver: a MIDI-style sequencer that writes the SPU registers
// directly (it doesn't call libspu/libsnd). Evidence: docs/sound.md.
//
// main, MINI1 and MINI2 each link their own copy of the driver: the code is the
// same, only the addresses differ. One header serves all three images:
//
//                        main          mini1         mini2
//   SndSeq  seq[24]      D_800F5B80_sndSeqs    D_8017EBB8_sndSeqs    D_8016F3F8_sndSeqs
//   SndVoice voice[24]   D_800E08B0_sndVoices    D_8017DB30_sndVoices    D_8016E370_sndVoices
//   SndCtl  ctl          D_800F7680_sndCtl    D_801806C0_sndCtl    D_80170F00_sndCtl
//
// A sequence slot plays a BGM sequence ("SSsq" data) or a sound effect (a program
// in an "SShd" bank). Each note it keys takes a voice. The voice array index is
// the SPU voice number.
//
// main also has alias symbols inside SndCtl (D_800F7688_sndBank = bank,
// D_800F769C_sndDmaBusy = dmaBusy, D_800F76B0_sndReverbType = reverbType, D_800F76B2_sndMono = mono). Keep those as
// they are: changing the symbol can change how the compiler shares address loads.

// Volume fades of one sequence (SndSeq.fade). Rows 0-4 are per MIDI channel,
// rows 5-9 fade the sequence's master volume (only element 0 is used).
// Snd_StartFade_800A0E90 starts a fade, Snd_StepFades_800A0C44 steps it each tick and clears all
// ten rows when nothing is left to fade.
typedef union SndFade {
    u8 rows[10][16];
    struct {
        u8 on[16];          // 0x00 channel fade active
        u8 target[16];      // 0x10 volume to reach
        u8 left[16];        // 0x20 ticks left
        u8 len[16];         // 0x30 total ticks
        u8 from[16];        // 0x40 volume at the start
        u8 mOn[16];         // 0x50 master fade active ([0] only)
        u8 mTarget[16];     // 0x60
        u8 mLeft[16];       // 0x70
        u8 mLen[16];        // 0x80
        u8 mFrom[16];       // 0x90
    } f;
} SndFade;

// A sequence slot: seq[24], 0x120 bytes each. The tick (Snd_Tick_8009BB70) walks all
// 24, reads events from data + pos and dispatches on the MIDI status byte.
typedef struct SndSeq {
    u8 status;              // 0x00 current MIDI status byte (0x80 off, 0x90 on, 0xA0 SE on, 0xB0 control, 0xC0 program, 0xE0 bend, 0xF0 meta)
    u8 runStatus;           // 0x01 last status seen, reused for running status (Snd_ReadEvent_800A049C)
    u8 data1;               // 0x02 first data byte: note or controller number
    u8 data2;               // 0x03 second data byte: velocity or controller value
    u8 pad04;               // 0x04 no access in retail or the prototype
    u8 data3;               // 0x05 third data byte (SE events: voice tag, copied to SndVoice.tag)
    u8 pad06[6];            // 0x06 no access in retail or the prototype
    s32 pos;                // 0x0C read offset into data; 0x110 = first event of an SSsq file
    u8 *data;               // 0x10 sequence data: +0 master volume, +0x10 16 x 16-byte channel records
    u8 pad14[4];            // 0x14 no access in retail or the prototype
    s32 stopped;            // 0x18 1 after a stop (Snd_StopOrPauseSeq_800A2C4C); pause/resume refuse to restart it
    u8 pad1C;               // 0x1C no access in retail or the prototype
    u8 seProg;              // 0x1D SE program (Snd_StartSE_8009EA20 prog)
    u8 pad1E;               // 0x1E no access in retail or the prototype
    u8 seKey;               // 0x1F SE key within the program (Snd_StartSE_8009EA20 key)
    u8 bank;                // 0x20 index into the bank table D_800E1240_sndBanks
    u8 toneLo;              // 0x21 first tone tried for a note on (Snd_EvNoteOn_8009C85C)
    u8 pad22;               // 0x22 no access in retail or the prototype
    u8 toneHi;              // 0x23 last tone tried
    u8 loaded;              // 0x24 a BGM sequence is open (Snd_OpenSeq_800A1E90); read as one word with 0x25-0x27
    u8 playing;             // 0x25 BGM is playing (Snd_PlaySeq_800A2BAC)
    u8 seActive;            // 0x26 slot holds a sound effect (Snd_StartSE_8009EA20)
    u8 sePlaying;           // 0x27 the sound effect is still reading events
    s32 loopPos;            // 0x28 pos to jump back to
    u8 pad2C[5];            // 0x2C no access in retail or the prototype
    u8 loopCount;           // 0x31 loops done so far
    u8 pad32;               // 0x32 no access in retail or the prototype
    u8 loopJump;            // 0x33 jump to loopPos after this tick (Snd_Tick_8009BB70)
    u8 pad34;               // 0x34 no access in retail or the prototype
    u8 loopStatus;          // 0x35 status byte at loopPos
    u8 fadeStop;            // 0x36 stop the sequence when the fade ends (Snd_FadeSeqTo_800A3034 with volume 0)
    u8 pad37;               // 0x37 no access in retail or the prototype
    u8 fading;              // 0x38 some fade row is active
    u8 pad39;               // 0x39 no access in retail or the prototype
    SndFade fade;           // 0x3A
    u16 keyOnLo;            // 0xDA voices to key on this tick, bits 0-15 (Snd_SetKeyOnBit_8009E514)
    u16 keyOnHi;            // 0xDC voices 16-23
    u16 keyOffLo;           // 0xDE voices to key off this tick (Snd_SetKeyOffBit_8009E5B8)
    u16 keyOffHi;           // 0xE0
    u8 seLoop;              // 0xE2 the loop came from controller 96 (an SE loop), not NRPN 20/30
    u8 seDone;              // 0xE3 the SE reached end of track (meta 0x2F); freed when its voices are
    u8 paused;              // 0xE4 (Snd_StopOrPauseSeq_800A2C4C modes 2/3)
    u8 seScaled;            // 0xE5 apply pitchScale / volScale to new notes (Snd_PlaySEEx_800A3298)
    u8 seReverb;            // 0xE6 force reverb on for this SE's voices
    u16 pitchScale;         // 0xE8 pitch multiplier, 0x1000 = 1.0 (Snd_SetSEPitchScale_800A36DC)
    u16 volScaleL;          // 0xEA volume multipliers, 0x1000 = 1.0 (Snd_SetSEVolScale_800A3650)
    u16 volScaleR;          // 0xEC
    u8 padEE[0x12];         // 0xEE no access in retail or the prototype
    u8 pitchScaleOn;        // 0x100 Snd_UpdateVoices_8009CEF8 re-applies pitchScale every tick
    u8 volScaleOn;          // 0x101 Snd_UpdateVoices_8009CEF8 re-applies volScaleL/R every tick
    u8 pad102[2];           // 0x102 unused in retail. In the prototype byte 0x102 was a third SE flag: its SE start
                            //      sets it when the SE data's byte 2 is 0, its end-of-track event clears it with
                            //      pitchScaleOn and volScaleOn (the clear retail's Snd_EvEndOfTrack_8009EB8C dropped),
                            //      and its SE note-off then
                            //      keys a voice off without checking the voice's sequence byte. MINI1/MINI2's prototype
                            //      drivers do the same
    u16 tempo;              // 0x104 SSsq +4, meta 0x51 (Snd_EvTempo_8009EC64); 60 for an SE
    u16 resolution;         // 0x106 ticks per beat, SSsq +2; 480 for an SE
    u8 tickRound;           // 0x108 Snd_ReadDeltaTime_800A029C rounded the last wait up
    s32 tickRem;            // 0x10C remainder carried to the next wait
    u32 tickTotal;          // 0x110 scaled delta time
    s32 wait;               // 0x114 driver ticks until the next event (delta time; SndCtl.rate ticks per second)
    u8 portaNote;           // 0x118 current note of a running portamento, written every tick (Snd_UpdateVoices_8009CEF8)
    u8 dataEntry;           // 0x119 last data entry (controller 6) or controller 98 value (the NRPN 30 loop count)
    u8 nrpnState;           // 0x11A SNDSEQ_NRPN_*; 2 after a tone select (read as 1)
    u8 nrpnParam;           // 0x11B parameter data entry (controller 6) edits: 4-11 ADSR, 15-19 reverb
    u8 nrpnTone;            // 0x11C tone whose ADSR is edited, 0xFF = all
    u16 susDir;             // 0x11E 0x4000 or 0: sustain-direction bit ORed into ADSR2 (NRPN param 12)
} SndSeq;

// SndSeq.nrpnState, from the code: read only by the NRPN LSB handler (controller 98, Snd_CtlNrpnLsb, the same in the
// main EXE, MINI1 and MINI2). DATA: the LSB value is kept as the data value (dataEntry, the NRPN 30 loop count) and
// nrpnParam cleared; the MSB handler (controller 99) writes it for NRPN 20 (loop start) and 30 (loop end). SELECT: the
// LSB value becomes nrpnParam, the parameter the next data entry (controller 6) edits; written for NRPN 16. 2 (written
// for NRPN 0-15 and 127, which also set nrpnTone) is read exactly as SELECT, so it keeps its number.
#define SNDSEQ_NRPN_DATA 0
#define SNDSEQ_NRPN_SELECT 1

// A voice: voice[24], 0x66 bytes each; index = SPU voice number.
// Snd_FreeVoices_800A056C frees a voice (0x33 halfwords cleared) when its envelope has
// died after key off.
typedef struct SndVoice {
    u16 active;             // 0x00 1 = in use
    u16 note;               // 0x02 key played
    u16 midiCh;             // 0x04 MIDI channel (status & 0xF)
    u16 seq;                // 0x06 owning SndSeq index, 0xFFFF = none
    u16 released;           // 0x08 keyed off, or a one-shot tone; can be freed / stolen
    u16 age;                // 0x0A allocation order, lowest is stolen first; 0xFFFF = free
    u16 sustain;            // 0x0C tone flag bit 0: waits for a note off
    u16 tone;               // 0x0E tone index in the program
    u16 vibWave;            // 0x10 vibrato waveform (index into D_800E1924_sndVibWaveIndex)
    u16 vibPhase;           // 0x12
    u16 vibOn;              // 0x14 set by modulation (controller 1)
    u16 vibDepth;           // 0x16 modulation value
    u16 damperHeld;         // 0x18 set at note on while the damper is down (0x7F); the next note off clears it instead of releasing
    u16 isSE;               // 0x1A voice belongs to a sound effect
    u16 noteKind;                  // 0x1C 4 for an SE note (Snd_EvSENoteOn), 0 for a sequence note (Snd_EvNoteOn); nonzero skips the bend term in vibrato
    u16 sePriority;         // 0x1E tone byte 1; a new SE may steal a voice of lower or equal priority
    u16 seGroup;            // 0x20 tone byte 0; a new SE of the same nonzero group replaces it
    u16 bank;               // 0x22 SndSeq.bank at note on
    u16 seProg;             // 0x24 SndSeq.seProg; never read
    u16 seKey;              // 0x26 SndSeq.seKey; never read
    u16 volChan;            // 0x28 channel volume x master (channel record +0xE)
    u16 volProg;            // 0x2A program volume
    u16 volVel;             // 0x2C velocity curve (D_800E1920_sndVelocityTable[velocity + 2])
    u16 volTone;            // 0x2E tone volume (tone +0xB)
    u16 panL;               // 0x30 pan law left (D_800B4250_panTable)
    u16 panR;               // 0x32 pan law right
    u16 chanVolume;             // 0x34 SndChannel.volume (controller 7) copied at note on; never read. Not volChan (= outVol, volume x master)
    u16 fine;               // 0x36 tone fine tune, used as s8 (tone +3)
    u16 bend;               // 0x38 pitch bend, 0x40 = centre (0xE0 events)
    u16 bendRange;          // 0x3A tone +0xD
    u16 vibRate;            // 0x3C vibrato step (controller 2); low 12 bits added to vibPhase
    u16 tag;                // 0x3E SndSeq.data3 at note on; SE control events address voices by (tag, note)
    u16 root;               // 0x40 tone root key (tone +2)
    u16 useScale;           // 0x42 voice uses SndSeq.pitchScale / volScale
    u16 portaOn;            // 0x44 portamento running (controller 65)
    u16 volSlideOn;         // 0x46 SE volume slide running (controller 7 in an SE)
    u16 panSlideOn;         // 0x48 SE pan slide running (controller 10 in an SE)
    u16 volMode;            // 0x4A tone +0xA: OR'd into the SPU volume's high byte (sweep mode)
    u16 pan;                // 0x4C 0x40 = centre
    u16 pitchNote;          // 0x4E pitch centre after portamento, 0x78 = none
    u16 volSlideTarget;     // 0x50
    u16 volSlideFrom;       // 0x52
    u16 volSlideRemain;       // 0x54 frames left
    u16 volSlideLen;        // 0x56 total frames
    u16 panSlideTarget;     // 0x58
    u16 panSlideFrom;       // 0x5A
    u16 panSlideLeft;       // 0x5C
    u16 panSlideLen;        // 0x5E
    u16 portaAmount;        // 0x60 semitones x10, bit 7 = downwards
    u16 portaLeft;          // 0x62 frames left
    u16 portaLen;           // 0x64 total frames
} SndVoice;

// Driver state: ctl, 0x40 bytes (the next symbol in MINI1/MINI2 is at +0x40).
typedef struct SndCtl {
    u8 voices;              // 0x00 voices in use (+1 per note on, -1 per free)
    u8 curSeq;              // 0x01 slot being ticked (Snd_Tick_8009BB70)
    u8 pad02;               // 0x02 no access in retail or the prototype
    u8 seVoiceMax;          // 0x03 voices sound effects may use (8; Snd_SetSEVoiceLimit_800A206C)
    u8 eventOk;             // 0x04 the current event was read (not skipped)
    u8 *bank;               // 0x08 current bank header ("SShd"; Snd_FindSEData_8009E90C)
    u8 singleTone;          // 0x0C stop after the first matching tone (Snd_EvNoteOn_8009C85C)
    u8 seVoices;            // 0x0D voices sound effects use now
    u8 pad0E;               // 0x0E no access in retail or the prototype
    u8 allocCursor;         // 0x0F round-robin voice search start (Snd_AllocVoice_8009DB94)
    u16 reverbOnLo;         // 0x10 written to SPU EON (0x1F801D98)
    u16 reverbOnHi;         // 0x12
    u16 noiseOnLo;          // 0x14 written to SPU NON (0x1F801D94)
    u16 noiseOnHi;          // 0x16
    s32 spuEvent;           // 0x18 OpenEvent(HwSPU) handle (Snd_Init_800A14CC)
    u16 dmaBusy;            // 0x1C an SPU DMA is running (Snd_StartSpuDma_800A132C); D_800F769C_sndDmaBusy
    u8 sePending;           // 0x1E the next SE takes sePitch / seVolL / seVolR (Snd_PlaySEEx_800A3298)
    u8 seReverb;            // 0x1F the next SE forces reverb (bit 7 of Snd_PlaySEEx_800A3298's bank argument)
    u16 sePitch;            // 0x20
    u16 seVolL;             // 0x22
    u16 seVolR;             // 0x24
    u8 fadeIn;              // 0x26 master volume fade in (Snd_StartMasterFadeIn_800A28D0)
    u8 fadeOut;             // 0x27 master volume fade out (Snd_StartMasterFadeOut_800A2970)
    u16 fadeLen;            // 0x28 frames
    u16 fadeInVol;          // 0x2A volume to reach
    u16 fadeOutL;           // 0x2C volume at the start of a fade out
    u16 fadeOutR;           // 0x2E
    u16 reverbType;         // 0x30 0 = off (Snd_SetReverbType_800A2110); D_800F76B0_sndReverbType
    u16 mono;               // 0x32 mix left and right (Snd_MaxVolume_800A1254); D_800F76B2_sndMono
    u8 dmaCallbackOn;       // 0x34 call D_800B4EAC_sndDmaCallback after the transfer queue drains
    u8 dmaQueued;           // 0x35 transfers waiting in D_800E1840_sndDmaQueue (max 0x20)
    u16 keyOnLo;            // 0x36 all slots' key-on bits this tick, written to SPU KON
    u16 keyOnHi;            // 0x38
    u16 keyOffLo;           // 0x3A written to SPU KOFF
    u16 keyOffHi;           // 0x3C
    u16 rate;               // 0x3E ticks per second: 60, or 50 (Snd_SetTickRate_800A2380)
} SndCtl;

// A MIDI channel record: 16 bytes, 16 per sequence at SndSeq.data + 0x10 + ch * 16
// (for an SE, at bank header + header[0x20] + 0x10). The data file supplies the
// initial values; control events edit them in place. The driver keeps a pointer to
// the current record (main D_800B4EA0_sndChannel, MINI1 D_8018070C_sndChannel, MINI2 D_80170F4C_sndChannel),
// set by Snd_LookupProgram_8009D950 for each event and by the loops that step all 16.
typedef struct SndChannel {
    u8 unk00;               // 0x00 file data: no code reads it, in retail or the prototype
    u8 unk01;               // 0x01 file data: no code reads it, in retail or the prototype
    u8 program;             // 0x02 program number (0xC0, Snd_EvProgramChange_8009ECB0)
    u8 volume;              // 0x03 channel volume (controller 7, Snd_CtlVolume_8009F2F8); faded by Snd_StepFades_800A0C44
    u8 pan;                 // 0x04 0x40 = centre (controller 10, Snd_CtlPan_8009F648); copied to SndVoice.pan
    u8 pad05[4];            // 0x05 file data: no code reads it, in retail or the prototype
    u8 modulation;          // 0x09 controller 1 (Snd_CtlModulation_8009ED28); SndVoice.vibDepth, 0 = no vibrato
    u8 bend;                // 0x0A pitch bend, 0x40 = centre (0xE0, Snd_EvPitchBend_800A0130); reset by a program change
    u8 damper;              // 0x0B controller 64 (Snd_CtlDamper_8009F988): 0 releases the sustained notes; a note on sets damperHeld only when 0x7F; reset to 0x40 by a program change
    u8 vibRate;             // 0x0C controller 2 (Snd_CtlVibratoRate_8009EF08); SndVoice.vibRate
    u8 pad0D;               // 0x0D file data: no code reads it, in retail or the prototype
    u8 outVol;              // 0x0E volume x master volume (data +0) >> 7 (>> 8 in Snd_OpenSeq_800A1E90); SndVoice.volChan
    u8 pad0F;               // 0x0F file data: no code reads it, in retail or the prototype
} SndChannel;

// A sequence file ("SSsq") as SndSeq.data holds it (Snd_OpenSeq_800A1E90): a 16-byte header, the
// 16 channel records, then the events.
typedef struct SndSeqFile {
    u8 masterVol;           // 0x00 master volume (SndChannel.outVol = volume x this >> 7)
    u8 unk01;               // 0x01 file data: no code reads it, in retail or the prototype
    u16 resolution;         // 0x02 SndSeq.resolution
    u16 tempo;              // 0x04 SndSeq.tempo
    u8 unk06[6];            // 0x06 file data: no code reads it, in retail or the prototype
    s32 magic;              // 0x0C "SSsq" (0x71735353)
    SndChannel ch[16];      // 0x10
    u8 events[1];           // 0x110 first event (SndSeq.pos starts here)
} SndSeqFile;

// A bank's SE data, at bank header + SndBankHdr.seProgOff: a 16-byte head, 24 channel records (one per SE
// slot: Snd_SetBankSEVolume_800A2720 steps all 24), then the program records, which the SE program table
// entries are offsets into (Snd_LookupProgram_8009D950).
typedef struct SndSeData {
    u8 masterVol;           // 0x00 SE master volume (SndChannel.outVol = volume x this >> 7, Snd_SetBankSEVolume_800A2720)
    u8 unk01[0xF];          // 0x01 file data: no code reads it, in retail or the prototype
    SndChannel ch[24];      // 0x10
    u8 programs[1];         // 0x190
} SndSeData;

// The SPU register block at 0x1F801C00. The driver keeps a pointer to it
// (main D_800E1934_spuRegs, MINI1 D_8017EBB4_spuRegs, MINI2 D_8016F3F4_spuRegs), set by
// Snd_Init_800A14CC. Register names follow the hardware (nocash psx-spx).
typedef struct SpuVoiceRegs {
    s16 volL;               // 0x00 left volume (Snd_VoiceSpuVolume_800A0B44 result)
    s16 volR;               // 0x02 right volume
    s16 pitch;              // 0x04 sample rate, 0x1000 = 44.1 kHz (Snd_CalcPitch_8009E674 result)
    u16 addr;               // 0x06 sample start / 8: SndTone.addr + SndBank.spuAddr
    u16 adsr1;              // 0x08 SndTone.adsr1; 0 at a hard stop (Snd_StopOrPauseSeq_800A2C4C)
    u16 adsr2;              // 0x0A SndTone.adsr2
    u16 adsrVol;            // 0x0C current envelope level; 0 = the voice can be freed (Snd_FreeVoices_800A056C)
    u16 repeatAddr;         // 0x0E loop address / 8 (not written by the driver)
} SpuVoiceRegs;

typedef struct SpuRegs {
    SpuVoiceRegs voice[24]; // 0x000
    s16 mainVolL;           // 0x180 (Snd_SetMasterVolume_800A24C0)
    s16 mainVolR;           // 0x182
    s16 reverbVolL;         // 0x184 cleared by Snd_Shutdown_800A17F8
    s16 reverbVolR;         // 0x186
    u16 keyOnLo;            // 0x188 KON, from SndCtl.keyOnLo each tick (Snd_Tick_8009BB70)
    u16 keyOnHi;            // 0x18A
    u16 keyOffLo;           // 0x18C KOFF, from SndCtl.keyOffLo
    u16 keyOffHi;           // 0x18E
    u16 pitchModLo;         // 0x190 PMON (not written by the driver)
    u16 pitchModHi;         // 0x192
    u16 noiseOnLo;          // 0x194 NON, from SndCtl.noiseOnLo
    u16 noiseOnHi;          // 0x196
    u16 reverbOnLo;         // 0x198 EON, from SndCtl.reverbOnLo
    u16 reverbOnHi;         // 0x19A
    u16 endxLo;             // 0x19C ENDX
    u16 endxHi;             // 0x19E
    u16 unk1A0;             // 0x1A0 SPU register 0x1F801DA0 (hardware); the sound driver never touches it
    u16 reverbAddr;         // 0x1A2 reverb work area start / 8
    u16 irqAddr;            // 0x1A4
    u16 xferAddr;           // 0x1A6 DMA transfer address / 8 (Snd_StartSpuDma_800A132C)
    u16 xferFifo;           // 0x1A8
    u16 ctrl;               // 0x1AA SPUCNT: bit 15 enable, bit 14 unmute, 8-13 noise clock, 4-5 transfer mode, 0-3 CD/ext input (Snd_SetInputEnable_800A29DC)
    u16 xferCtrl;           // 0x1AC transfer control, 4 = normal (Snd_Init_800A14CC)
    u16 stat;               // 0x1AE SPUSTAT
    s16 cdVolL;             // 0x1B0 CD audio volume (Snd_SetCDVolume_800A2AF4)
    s16 cdVolR;             // 0x1B2
    s16 extVolL;            // 0x1B4 external input volume (Snd_SetExtVolume_800A2B50)
    s16 extVolR;            // 0x1B6
    u16 curVolL;            // 0x1B8 current main volume; the fade out starts from it (Snd_StartMasterFadeOut_800A2970 in snd.c; Snd_StartMasterFadeOut_80134064 in ski)
    u16 curVolR;            // 0x1BA
} SpuRegs;

// A bank header ("SShd" data), passed to Snd_OpenBank_800A1B3C. The offsets are from the
// header start. The driver keeps the current one in main D_800E1930_sndBankHeader,
// MINI1 D_8017EBB0_sndBankHeader, MINI2 D_8016F3F0_sndBankHeader (Snd_SelectSlot_8009D8A8,
// Snd_FindSEData_8009E90C) and in SndCtl.bank.
typedef struct SndBankHdr {
    s32 unk00;              // 0x00 file data: no code reads it, in retail or the prototype
    s32 sampleSize;         // 0x04 bytes of sample data DMA'd to the SPU (Snd_OpenBank_800A1B3C)
    s32 unk08;              // 0x08 file data: no code reads it, in retail or the prototype
    s32 magic;              // 0x0C "SShd" (0x64685353)
    s32 progOff;            // 0x10 program table for BGM sequences; -1 = none (Snd_LookupProgram_8009D950)
    s32 velOff;             // 0x14 velocity curve (D_800E1920_sndVelocityTable)
    s32 vibOff;             // 0x18 vibrato waveforms (D_800E1924_sndVibWaveIndex)
    s32 seMapOff;           // 0x1C SE map: u16 count, then per program the offset of its key list (D_800E192C_sndSEMap)
    s32 seProgOff;          // 0x20 SE program table; its channel records start at +0x10; -1 = no SEs
} SndBankHdr;

// An open bank: main D_800E1240_sndBanks, MINI1 D_8017E4C0_sndBanks, MINI2 D_8016ED00_sndBanks,
// 127 x 12 bytes. SndSeq.bank and SndVoice.bank index it.
typedef struct SndBank {
    s32 used;               // 0x00 1 = open (Snd_OpenBank_800A1B3C / Snd_CloseBank_800A1DAC)
    SndBankHdr *hdr;        // 0x04
    s32 spuAddr;            // 0x08 sample base in SPU RAM / 8; added to SndTone.addr at note on
} SndBank;

// A tone (one sample zone of a program), 16 bytes. The driver keeps a pointer to the
// current program's tones (main D_800B4EB0_sndTone, MINI1 D_80180704_sndTone,
// MINI2 D_80170F44_sndTone), set by Snd_LookupProgram_8009D950; note on steps it by the tone index.
typedef struct SndTone {
    u8 keyLo;               // 0x00 lowest key (Snd_ToneKeyInRange_8009E614); SE group for an SE tone (SndVoice.seGroup)
    u8 keyHi;               // 0x01 highest key; SE priority for an SE tone (SndVoice.sePriority)
    u8 root;                // 0x02 root key (SndVoice.root); the noise clock for a noise tone
    u8 fine;                // 0x03 fine tune, read as s8 (SndVoice.fine)
    u16 addr;               // 0x04 sample address / 8 within the bank (SpuVoiceRegs.addr)
    u16 adsr1;              // 0x06 SpuVoiceRegs.adsr1; data entry params 4-7 edit it (Snd_CtlDataEntry_8009FBE8)
    u16 adsr2;              // 0x08 SpuVoiceRegs.adsr2; params 8-11
    u8 volMode;             // 0x0A SndVoice.volMode (SPU volume sweep bits)
    u8 volume;              // 0x0B SndVoice.volTone
    u8 pan;                 // 0x0C 0x40 = centre (Snd_CalcPan_8009E864)
    u8 bendRange;           // 0x0D SndVoice.bendRange
    u8 vibWave;             // 0x0E SndVoice.vibWave
    u8 flags;               // 0x0F SNDTONE_*
} SndTone;

// SndTone.flags, from the code: read only by the note-on handlers (Snd_EvNoteOn and Snd_EvSENoteOn, the same in the
// main EXE, MINI1 and MINI2), each bit with one meaning there. SUSTAIN: the voice waits for a note off
// (SndVoice.sustain 1, released 0); without it the voice is marked released at once, free to be stolen. NOISE (SE note
// on only): the voice plays the SPU noise source, its clock from the tone's root byte; without it the voice's noise bit
// is cleared. PROG_BEND_RANGE: the pitch bend range comes from the program (byte 4) instead of the tone. VIBRATO:
// vibrato on (a music note also needs the channel's modulation; an SE note gets depth 0x7F); PROG_VIB_WAVE: its wave
// from the program (byte 5) instead of the tone. REVERB: the voice's reverb bit is set (an SE note that asks for reverb
// itself gets it either way); without it cleared.
#define SNDTONE_SUSTAIN 0x01
#define SNDTONE_NOISE 0x02
#define SNDTONE_PROG_BEND_RANGE 0x10
#define SNDTONE_VIBRATO 0x20
#define SNDTONE_PROG_VIB_WAVE 0x40
#define SNDTONE_REVERB 0x80

// Game-side sound state, main D_800BF730_sound (0x18 bytes). Aliases inside it:
// D_800BF732_soundBgmBank = bank[1], D_800BF734_soundStageBank = bank[2].
typedef struct SoundState {
    s16 bank[3];            // 0x00 bank handles, -1 = none: [0] Sound_LoadBank_80086D84(1), [1] the bank Sound_OpenBGM_80087460 opens the BGM on (2), [2] Sound_LoadBank_80086D84(3), or the second bank of the (2) file; SE ids pick one by their first byte
    s16 bgmSeq;             // 0x06 BGM sequence handle (Sound_OpenBGM_80087460), -1 = none
    s16 layered;            // 0x08 the BGM crossfade layer is on (Sound_UpdateBGMLayers_8008772C)
    s16 masterVol;          // 0x0A 0x7F at init; Sound_Init_80086110 passes it (alias D_800BF73A_soundMasterVol) to Snd_SetMasterVolume_800A24C0, which writes the SPU main-volume register (SpuRegs.mainVolL/R)
    s16 layerVol;           // 0x0C volume the layer channels fade in to, and the original channels fade back to when the layer ends
    s16 bgmVol;             // 0x0E BGM volume 0..0x7F, default 0x4B (Sound_ResetVolume_80086500)
    s16 seVol;              // 0x10 SE volume 0..0x7F, default 0x7F
    s16 savedBgmVol;        // 0x12 Sound_SaveVolume_800865B4 / Sound_RestoreVolume_800865D4
    s16 savedSeVol;         // 0x14
    s16 startedBgmSeq;      // 0x16 sequence Sound_StartBGM_80087534 started, -1 = none; -1 already while a fade-out runs
                            //      (seen in game); alias D_800BF746_soundStartedBgm
} SoundState;

extern s32 Sound_FreeLoopSlot_800881F8(s32);
extern s32 Sound_PlayLooped_800879B8(s32, s32);
#ifndef DECLARES_Sound_PlaySE_800878D0
extern s32 Sound_PlaySE_800878D0(s32 id);
#endif
extern s32 Sound_SetBGMVolume_80086488(s32, s32);
extern s32 Sound_StartBGM_80087534(void);
extern s32 Sound_StopAndUnload_800870A8(s32);
extern s32 Sound_StopSEResetVolume_80086248(void);
extern s32 Sound_StopSE_80088144(s32 sound, s32 handle);

// defined elsewhere; declared here for the prototypes below
struct VolumeOut;

// src/game/sound/snd.c
extern void Snd_Tick_8009BB70(void);
extern s16 Snd_OpenBank_800A1B3C(u32 src, SndBankHdr *hdr, u32 spu);
#ifndef DECLARES_Snd_IsDmaBusy_800A1D88
extern int Snd_IsDmaBusy_800A1D88(void);
#endif
extern s16 Snd_CloseBank_800A1DAC(s16 bank);
extern s16 Snd_OpenSeq_800A1E90(s16 bank, u8 *data);
extern s16 Snd_FadeChannel_800A26AC(s16 seq, s16 ch, s16 target, s16 frames);
#ifndef DECLARES_Snd_PlaySE_800A3238
extern s32 Snd_PlaySE_800A3238(s32 bank, s32 prog, s32 key);
#endif
#ifndef DECLARES_Snd_PlaySEEx_800A3298
extern s16 Snd_PlaySEEx_800A3298(u8 bank, u8 prog, u8 key, s16 volL, s16 volR, s16 pitch);
#endif
extern void Snd_Init_800A14CC(void);
extern void Snd_Shutdown_800A17F8(void);
extern s16 Snd_QueueSpuWrite_800A1910(u32 src, u32 spu, u32 size);
extern s16 Snd_GetDmaBusy_800A1B04(void);
extern s16 Snd_CloseSeq_800A201C(s16 seq);
extern s16 Snd_SetSEVoiceLimit_800A206C(s16 limit);
extern void Snd_SetReverbType_800A2110(s16 type);
extern void Snd_SetReverbDepth_800A21D4(s16 depthL, s16 depthR);
extern void Snd_SetMono_800A2374(s16 on);
extern void Snd_SetTickRate_800A2380(s16 mode);
extern void Snd_SetMasterVolume_800A24C0(s32 left, s32 right);
extern s16 Snd_SetSeqVolume_800A2508(s16 seq, s16 vol);
extern s16 Snd_SetBankSEVolume_800A2720(s16 id, s16 vol);
extern void Snd_SetInputEnable_800A29DC(s16 on, s16 cd);
extern void Snd_SetCDVolume_800A2AF4(s16 left, s16 right);
extern void Snd_SetExtVolume_800A2B50(s16 left, s16 right);
extern void Snd_PlaySeq_800A2BAC(s16 seq);
extern void Snd_StopOrPauseSeq_800A2C4C(s16 seq, s16 mode);
extern s32 Snd_FadeInSeq_800A2F1C(s16 seq, s16 frames, s16 target);
extern s16 Snd_FadeSeqTo_800A3034(s16 seq, s16 frames, s16 target);
extern s16 Snd_GetChannelProgram_800A31B8(s16 seq, s16 ch, s16 skip);
extern void Snd_StopSE_800A337C(s16 seq);
extern void Sound_StopAllSE_800A350C(s16 clear);
extern void Snd_SetSEVolScale_800A3650(s16 seq, s16 volL, s16 volR);
extern void Snd_SetSEPitchScale_800A36DC(s16 seq, s32 scale);

// src/game/sound/sound.c
#ifndef DECLARES_Sound_SetVolume_800863BC
extern s32 Sound_SetVolume_800863BC(s32 seVol, s32 bgmVol);
#endif
#ifndef DECLARES_Sound_GetBGMSeq_800864E0
extern short Sound_GetBGMSeq_800864E0(void);
#endif
#ifndef DECLARES_Sound_GetStartedBGMSeq_800864F0
extern short Sound_GetStartedBGMSeq_800864F0(void);
#endif
extern s32 Sound_GetVolume_8008658C(struct VolumeOut *out);
extern s32 Sound_Shutdown_80087334(void);
extern s32 Sound_PlaySEAt_80087AF8(s32 se, Vec3u *pos);
#ifndef DECLARES_Sound_SetSEPosVolume_80087C0C
extern int Sound_SetSEPosVolume_80087C0C(int unused, short handle, short range, void *position);
#endif
#ifndef DECLARES_Sound_ScaleSEVolume_80087C7C
extern s32 Sound_ScaleSEVolume_80087C7C(s16 unused, s16 handle, s16 num, s16 den);
#endif
#ifndef DECLARES_Sound_SetSEPitch_80087D00
extern s32 Sound_SetSEPitch_80087D00(s32 unused, s16 handle, s16 pitch);
#endif
#ifndef DECLARES_Sound_SetStereo_80087D3C
extern s32 Sound_SetStereo_80087D3C(s16 stereo);
#endif
#ifndef DECLARES_Sound_FindLoopHandle_80088358
extern s16 Sound_FindLoopHandle_80088358(s16 sound);
#endif
extern s16 Sound_AddLoopEntry_8008850C(s32 sound, s32 rangeOrMonkey, void *posPtr);
extern s32 Sound_ClearFrameSE_80088650(void);
extern s32 Sound_Init_80086110(void);
extern int Sound_Reset_80086220(void);
extern s32 Sound_SetCDVolume_80086320(s32 mode);
extern s32 Sound_ResetVolume_80086500(s32 apply);
extern s32 Sound_SaveVolume_800865B4(void);
extern s32 Sound_RestoreVolume_800865D4(void);
extern s32 Sound_StartRoomLoops_80086618(void);
extern s32 Sound_SetLoopsAudible_80086860(s32 audible);
extern s32 Sound_UpdateLoops_80086944(void);
extern s32 Sound_LoadBank_80086D84(s32 bank);
extern s32 Sound_RoomSwapsBGM_80086FD8(s32 newRoom, s32 oldRoom);
extern s32 Sound_OpenBGM_80087460(void);
extern s32 Sound_FadeOutBGM_800876E4(void);
extern s32 Sound_StopLoop_800881A8(s16 sound, s32 handle);
extern s32 Sound_StartLoop_8008839C(s32 quietStart, s32 sound, s32 rangeOrMonkey);
extern s32 Sound_PlayLoopedAddSlot_80088590(s16 quietStart, s16 sound);
extern s32 Sound_GetSEInfo_80088620(s32 id, s32 *prog, s32 *key);

// src/game/unsorted/func_800A0BEC.c
#ifndef DECLARES_Snd_LerpU8_800A0BEC
extern u8 Snd_LerpU8_800A0BEC(u8 arg0, u8 arg1, s32 arg2, u8 arg3);
#endif

// Reverb modes: Sony's SPU_REV_MODE_* (LIBSPU.H), the Snd_SetReverbType_800A2110 argument (also in the MINI1 and MINI2
// driver copies). The game's 33-halfword table D_800B4290_sndReverbTable holds, row for row, Sony's libspu presets in
// mode order: halfwords 1-32 of the nine rows are in Psy-Q 4.5 LIBSPU.LIB, 68 bytes apart (ROOM .. PIPE; Snd_SetReverbType
// uses row mode - 1). Only the modes the code names here. (Sony header)
#define SPU_REV_MODE_STUDIO_C 4     // the mode the game sets (Sound_Init_80086110 and the minigame mains)
#define SPU_REV_MODE_ECHO 7         // Snd_SetReverbDelay_800A2264 / Snd_SetReverbFeedback_800A230C act only with mode ECHO or DELAY
#define SPU_REV_MODE_DELAY 8

// Sound_StopAndUnload_800870A8's modes, from the code (sound.c): every mode stops the BGM
// sequence first; 0 then closes it, clears the loop table, stops every SE and closes sound banks 0-2; 1 does the same
// but keeps bank 0; 2 does nothing more; 3 only closes the sequence.
#define SOUND_UNLOAD_ALL 0
#define SOUND_UNLOAD_KEEP_BANK0 1
#define SOUND_UNLOAD_NONE 2
#define SOUND_UNLOAD_BGM 3

#endif
