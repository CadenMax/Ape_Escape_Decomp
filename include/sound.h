#ifndef SOUND_H
#define SOUND_H

// The sound driver: a MIDI-style sequencer that writes the SPU registers
// directly (it doesn't call libspu/libsnd). Evidence: docs/sound.md.
//
// main, MINI1 and MINI2 each link their own copy of the driver: the code is the
// same, only the addresses differ. One header serves all three images:
//
//                        main          mini1         mini2
//   SndSeq  seq[24]      D_800F5B80_sndSeqs    D_8017EBB8    D_8016F3F8
//   SndVoice voice[24]   D_800E08B0_sndVoices    D_8017DB30    D_8016E370
//   SndCtl  ctl          D_800F7680_sndCtl    D_801806C0    D_80170F00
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
    u8 pad04;
    u8 data3;               // 0x05 third data byte (SE events: voice tag, copied to SndVoice.tag)
    u8 pad06[6];
    s32 pos;                // 0x0C read offset into data; 0x110 = first event of an SSsq file
    u8 *data;               // 0x10 sequence data: +0 master volume, +0x10 16 x 16-byte channel records
    u8 pad14[4];
    s32 stopped;            // 0x18 1 after a stop (Snd_StopSeq_800A2C4C); pause/resume refuse to restart it
    u8 pad1C;
    u8 seProg;              // 0x1D SE program (Snd_StartSE_8009EA20 arg1)
    u8 pad1E;
    u8 seKey;               // 0x1F SE key within the program (Snd_StartSE_8009EA20 arg2)
    u8 bank;                // 0x20 index into the bank table D_800E1240_sndBanks
    u8 toneLo;              // 0x21 first tone tried for a note on (Snd_EvNoteOn_8009C85C)
    u8 pad22;
    u8 toneHi;              // 0x23 last tone tried
    u8 loaded;              // 0x24 a BGM sequence is open (Snd_OpenSeq_800A1E90); read as one word with 0x25-0x27
    u8 playing;             // 0x25 BGM is playing (Snd_PlaySeq_800A2BAC)
    u8 seActive;            // 0x26 slot holds a sound effect (Snd_StartSE_8009EA20)
    u8 sePlaying;           // 0x27 the sound effect is still reading events
    s32 loopPos;            // 0x28 pos to jump back to
    u8 pad2C[5];
    u8 loopCount;           // 0x31 loops done so far
    u8 pad32;
    u8 loopJump;            // 0x33 jump to loopPos after this tick (Snd_Tick_8009BB70)
    u8 pad34;
    u8 loopStatus;          // 0x35 status byte at loopPos
    u8 fadeStop;            // 0x36 stop the sequence when the fade ends (Snd_FadeSeqTo_800A3034 with volume 0)
    u8 pad37;
    u8 fading;              // 0x38 some fade row is active
    u8 pad39;
    SndFade fade;           // 0x3A
    u16 keyOnLo;            // 0xDA voices to key on this tick, bits 0-15 (Snd_SetKeyOnBit_8009E514)
    u16 keyOnHi;            // 0xDC voices 16-23
    u16 keyOffLo;           // 0xDE voices to key off this tick (Snd_SetKeyOffBit_8009E5B8)
    u16 keyOffHi;           // 0xE0
    u8 seLoop;              // 0xE2 the loop came from controller 96 (an SE loop), not NRPN 20/30
    u8 seDone;              // 0xE3 the SE reached end of track (meta 0x2F); freed when its voices are
    u8 paused;              // 0xE4 (Snd_StopSeq_800A2C4C modes 2/3)
    u8 seScaled;            // 0xE5 apply pitchScale / volScale to new notes (Snd_PlaySEEx_800A3298)
    u8 seReverb;            // 0xE6 force reverb on for this SE's voices
    u8 padE7;
    u16 pitchScale;         // 0xE8 pitch multiplier, 0x1000 = 1.0 (Snd_SetSEPitchScale_800A36DC)
    u16 volScaleL;          // 0xEA volume multipliers, 0x1000 = 1.0 (Snd_SetSEVolScale_800A3650)
    u16 volScaleR;          // 0xEC
    u8 padEE[0x12];
    u8 pitchScaleOn;        // 0x100 Snd_UpdateVoices_8009CEF8 re-applies pitchScale every tick
    u8 volScaleOn;          // 0x101 Snd_UpdateVoices_8009CEF8 re-applies volScaleL/R every tick
    u8 pad102[2];
    u16 tempo;              // 0x104 SSsq +4, meta 0x51 (Snd_EvTempo_8009EC64); 60 for an SE
    u16 resolution;         // 0x106 ticks per beat, SSsq +2; 480 for an SE
    u8 tickRound;           // 0x108 Snd_ReadDeltaTime_800A029C rounded the last wait up
    u8 pad109[3];
    s32 tickRem;            // 0x10C remainder carried to the next wait
    u32 tickTotal;          // 0x110 scaled delta time
    s32 wait;               // 0x114 frames until the next event (delta time)
    u8 portaNote;           // 0x118 note reached by the last portamento
    u8 dataEntry;           // 0x119 last data entry value (the NRPN 30 loop count)
    u8 nrpnState;           // 0x11A 0 none, 1 after NRPN 0x10, 2 after a tone select
    u8 nrpnParam;           // 0x11B parameter data entry (controller 6) edits: 4-11 ADSR, 15-19 reverb
    u8 nrpnTone;            // 0x11C tone whose ADSR is edited, 0xFF = all
    u8 pad11D;
    u16 susDir;             // 0x11E 0x4000 or 0: sustain-direction bit ORed into ADSR2 (NRPN param 12)
} SndSeq;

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
    u16 damperHeld;         // 0x18 note off arrived while the damper pedal was down
    u16 isSE;               // 0x1A voice belongs to a sound effect
    u16 unk1C;              // 0x1C 4 for an SE voice, else 0; nonzero skips bend-into-vibrato (Snd_UpdateVoices_8009CEF8)
    u16 sePriority;         // 0x1E tone byte 1; a new SE may steal a voice of lower or equal priority
    u16 seGroup;            // 0x20 tone byte 0; a new SE of the same nonzero group replaces it
    u16 bank;               // 0x22 SndSeq.bank at note on
    u16 seProg;             // 0x24 SndSeq.seProg
    u16 seKey;              // 0x26 SndSeq.seKey
    u16 volChan;            // 0x28 channel volume x master (channel record +0xE)
    u16 volProg;            // 0x2A program volume
    u16 volVel;             // 0x2C velocity curve (D_800E1920_sndVelocityTable[velocity + 2])
    u16 volTone;            // 0x2E tone volume (tone +0xB)
    u16 panL;               // 0x30 pan law left (D_800B4250_panTable)
    u16 panR;               // 0x32 pan law right
    u16 unk34;              // 0x34 channel volume byte at note on (not read back)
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
    u16 volSlideLeft;       // 0x54 frames left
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
    u8 pad02;
    u8 seVoiceMax;          // 0x03 voices sound effects may use (8; Snd_SetSEVoiceLimit_800A206C)
    u8 eventOk;             // 0x04 the current event was read (not skipped)
    u8 pad05[3];
    u8 *bank;               // 0x08 current bank header ("SShd"; Snd_FindSETone_8009E90C)
    u8 singleTone;          // 0x0C stop after the first matching tone (Snd_EvNoteOn_8009C85C)
    u8 seVoices;            // 0x0D voices sound effects use now
    u8 pad0E;
    u8 allocCursor;         // 0x0F round-robin voice search start (Snd_AllocVoice_8009DB94)
    u16 reverbOnLo;         // 0x10 written to SPU EON (0x1F801D98)
    u16 reverbOnHi;         // 0x12
    u16 noiseOnLo;          // 0x14 written to SPU NON (0x1F801D94)
    u16 noiseOnHi;          // 0x16
    s32 spuEvent;           // 0x18 OpenEvent(HwSPU) handle (Snd_Init_800A14CC)
    u16 dmaBusy;            // 0x1C an SPU DMA is running (Snd_StartSpuDma_800A132C); D_800F769C_sndDmaBusy
    u8 sePending;           // 0x1E the next SE takes sePitch / seVolL / seVolR (Snd_PlaySEEx_800A3298)
    u8 seReverb;            // 0x1F the next SE forces reverb (SE id bit 7)
    u16 sePitch;            // 0x20
    u16 seVolL;             // 0x22
    u16 seVolR;             // 0x24
    u8 fadeIn;              // 0x26 master volume fade in (func_800A28D0)
    u8 fadeOut;             // 0x27 master volume fade out (func_800A2970)
    u16 fadeLen;            // 0x28 frames
    u16 fadeInVol;          // 0x2A volume to reach
    u16 fadeOutL;           // 0x2C volume at the start of a fade out
    u16 fadeOutR;           // 0x2E
    u16 reverbType;         // 0x30 0 = off (Snd_SetReverbType_800A2110); D_800F76B0_sndReverbType
    u16 mono;               // 0x32 mix left and right (Snd_MonoMix_800A1254); D_800F76B2_sndMono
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
    u8 unk00;               // 0x00
    u8 unk01;               // 0x01
    u8 program;             // 0x02 program number (0xC0, Snd_EvProgramChange_8009ECB0)
    u8 volume;              // 0x03 channel volume (controller 7, Snd_CtlVolume_8009F2F8); faded by Snd_StepFades_800A0C44
    u8 pan;                 // 0x04 0x40 = centre (controller 10, Snd_CtlPan_8009F648); copied to SndVoice.pan
    u8 pad05[4];
    u8 modulation;          // 0x09 controller 1 (Snd_CtlModulation_8009ED28); SndVoice.vibDepth, 0 = no vibrato
    u8 bend;                // 0x0A pitch bend, 0x40 = centre (0xE0, Snd_EvPitchBend_800A0130); reset by a program change
    u8 damper;              // 0x0B controller 64 (Snd_CtlDamper_8009F988); 0x7F holds notes; reset to 0x40 by a program change
    u8 vibRate;             // 0x0C controller 2 (Snd_CtlVibratoRate_8009EF08); SndVoice.vibRate
    u8 pad0D;
    u8 outVol;              // 0x0E volume x master volume (data +0) >> 7; SndVoice.volChan
    u8 pad0F;
} SndChannel;

#endif
