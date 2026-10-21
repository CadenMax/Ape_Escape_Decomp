#include "ctx.h"

typedef struct UnkStruct8008850C {
    s16 id;                             // sound id; high nibble = type (0 plain; 0x1000 no position, volume set only while a transition runs (0x1000 scaled by the transition timer); 0x2000 point; 0x3000/0x4000 line; 0x5000 kept by Sound_StartRoomLoops; 0x6000 follows a monkey; 0x7000 follows posPtr); -1 = free
    s16 handle;                         // Snd_PlaySE/Snd_PlaySEEx result (SndSeq slot); -1 = none
    s8 pad4[0xC]; // 0x04
    s16 rangeOrMonkey;                  // Sound_CalcPosVolume range for types 0x2000/0x7000 (room loops copy their range here); for type 0x6000 the D_800E55C0_monkeys index (Monkey_Draw / Monkey_StartFly pass curMonkey->id via Sound_StartLoop)
    s16 playing;                        // 1 while the handle plays, 0 after it is stopped or failed to start
    s16 slot;                           // own index in the table; -1 = free
    s16 quietStart;                     // 1 = Sound_PlayLooped(1, ...) started it through Snd_PlaySEEx at volume 1/1 (of 0x1000), and Sound_SetLoopsAudible(1) leaves its volume alone; only plain (type 0) ids store it; 16 of the 25 files that call Sound_PlayLooped(1, ...) also call Sound_SetSEPosVolume
    s32 posPtr;                         // position the sound follows (type 0x7000)
} UnkStruct8008850C;

extern UnkStruct8008850C *Sound_AllocLoopSlot_800882A8(void);
extern s32 Sound_PlayLooped_800879B8(s16, s16);
extern void printf(char *, s16);
extern char D_800A635C_strSndLoopGetErrorAdd[];

// Plays SE id with Sound_PlayLooped, then claims a loop-table slot for the same id and handle (Sound_PlayLooped claims one itself only for plain type-0 ids, so for the typed 0x50AD / 0x50AE ids its callers pass this is the only slot). Callers: the Specter Land ride code in bns.09C000 (rooms 48-4C).
s32 Sound_PlayLoopedAddSlot_80088590(s16 quietStart, s16 sound) {
    s32 idx;
    UnkStruct8008850C *slot;

    idx = Sound_PlayLooped_800879B8(quietStart, sound);
    if (idx < 0) {
        return -1;
    }

    slot = Sound_AllocLoopSlot_800882A8();
    if (slot == 0) {
        printf(D_800A635C_strSndLoopGetErrorAdd, sound);
        return -1;
    }

    slot->id = sound;
    slot->handle = idx;
    slot->playing = 1;
    return idx;
}
