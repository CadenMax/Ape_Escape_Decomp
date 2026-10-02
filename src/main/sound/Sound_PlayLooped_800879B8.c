#include "ctx.h"
#include "sound.h"

typedef struct SoundEntry {
    s16 bank;                           // SoundState.bank index (0 common, 1 stage BGM bank, 2 stage SEs)
    s16 prog;                           // SE program in the bank (Snd_PlaySE prog); the Sound Test prints it as "B"
    s16 key;                            // SE key within the program (Snd_PlaySE key); the Sound Test prints it as "No"
    s16 handle;                         // result of the last play (SndSeq slot, -1 = failed)
} SoundEntry;

typedef struct UnkStruct8008850C {
    s16 id;                             // sound id; high nibble = type (0 plain; 0x1000 no position, volume set only while a transition runs (0x1000 scaled by the transition timer); 0x2000 point; 0x3000/0x4000 line; 0x5000 kept by Sound_StartRoomLoops; 0x6000 follows a monkey; 0x7000 follows posPtr); -1 = free
    s16 handle;                         // Snd_PlaySE/Snd_PlaySEEx result (SndSeq slot); -1 = none
    s8 pad4[0xC]; // 0x04
    s16 rangeOrMonkey;                  // Sound_CalcPosVolume range for types 0x2000/0x7000 (room loops copy their range here); for type 0x6000 the D_800E55C0_monkeys index (Monkey_Draw / Monkey_StartFly pass curMonkey->id via Sound_StartLoop)
    s16 playing;                        // 1 while the handle plays, 0 after it is stopped or failed to start
    s16 slot;                           // own index in the table; -1 = free
    s16 quietStart;                     // 1 = Sound_PlayLooped(1, ...) started it through Snd_PlaySEEx at volume 1/1 (of 0x1000), and Sound_SetLoopsAudible(1) leaves its volume alone; only plain (type 0) ids store it; probably positional: most callers passing 1 then set the volume with Sound_SetSEPosVolume
    s32 posPtr;                         // position the sound follows (type 0x7000)
} UnkStruct8008850C;

extern SoundState D_800BF730_sound;
extern SoundEntry D_800B2DC8_seTable[];
extern char D_800A6320_strSndErrorOnLoop[];
extern char D_800A633C_strSndLoopGetError[];

extern UnkStruct8008850C *Sound_AllocLoopSlot_800882A8(void);
extern s16 Snd_PlaySEEx_800A3298(s32, s32, s32, s32, s32, s32);
extern s16 Snd_PlaySE_800A3238(s32, s32, s32);
extern void func_800A3800();

s32 Sound_PlayLooped_800879B8(s32 quietStart, s32 sound) {
    s16 *tbl;
    SoundEntry *base;
    SoundEntry *p;
    s16 idx;
    s16 i;
    s32 id;
    s32 handle;
    UnkStruct8008850C *e;

    idx = sound & 0xFFF;
    tbl = D_800BF730_sound.bank;
    base = D_800B2DC8_seTable;
    p = &base[idx];
    id = tbl[p->bank];
    if (id < 0) {
        return -1;
    }
    if (quietStart == 0) {
        handle = Snd_PlaySE_800A3238(id, p->prog, p->key);
    } else {
        handle = Snd_PlaySEEx_800A3298(id, p->prog, p->key, 1, 1, 0x1000);
    }
    if (handle < 0) {
        i = idx;
        func_800A3800(D_800A6320_strSndErrorOnLoop, i, D_800B2DC8_seTable[i].prog, D_800B2DC8_seTable[i].key);
        return -1;
    }
    if ((sound & ~0xFFF) == 0) {
        e = Sound_AllocLoopSlot_800882A8();
        if (e == 0) {
            func_800A3800(D_800A633C_strSndLoopGetError);
            return -1;
        }
        e->id = sound;
        e->handle = handle;
        e->playing = 1;
        e->quietStart = quietStart;
    }
    return handle;
}
