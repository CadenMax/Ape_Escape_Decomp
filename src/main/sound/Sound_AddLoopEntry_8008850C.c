#include "ctx.h"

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

extern char D_800A635C_strSndLoopGetErrorAdd[];
extern UnkStruct8008850C *Sound_AllocLoopSlot_800882A8();
extern void func_800A3800(char *, s32);

s16 Sound_AddLoopEntry_8008850C(s32 sound, s32 rangeOrMonkey, s32 posPtr) {
    UnkStruct8008850C *p;
    s32 id;

    id = sound & 0xFFF;
    p = Sound_AllocLoopSlot_800882A8();
    if (p == 0) {
        func_800A3800(D_800A635C_strSndLoopGetErrorAdd, id);
        return -1;
    }
    p->handle = -1;
    p->playing = 0;
    p->id = sound;
    p->rangeOrMonkey = rangeOrMonkey;
    p->posPtr = posPtr;
    return p->slot;
}
