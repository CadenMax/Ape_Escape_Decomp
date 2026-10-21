#include "ctx.h"

typedef struct Unk800BF430 {
    s16 id;                             // sound id; high nibble = type (0 plain; 0x1000 no position, volume set only while a transition runs (0x1000 scaled by the transition timer); 0x2000 point; 0x3000/0x4000 line; 0x5000 kept by Sound_StartRoomLoops; 0x6000 follows a monkey; 0x7000 follows posPtr); -1 = free
    s16 handle;                         // Snd_PlaySE/Snd_PlaySEEx result (SndSeq slot); -1 = none
    s16 posX;                           // source position X (Sound_CalcPosVolume reads +4 as an SVECTOR)
    s16 posY;                           // source position Y
    s16 posZ;                           // source position Z
    s16 rangeXY;                        // type 0x4000 (any line type but 0x3000): cutoff distance measured in the X-Y plane from (posX, posY - offsetY), i.e. from a line along Z; full volume within 0x800, fading linearly to silent at this distance, silent beyond it
    s16 offsetY;                        // subtracted from posY by the line types
    s16 rangeYZ;                        // type 0x3000: cutoff distance measured in the Y-Z plane from (posY - offsetY, posZ), i.e. from a line along X; full volume within 0x800, fading linearly to silent at this distance, silent beyond it
    s16 rangeOrMonkey;                  // Sound_CalcPosVolume range for types 0x2000/0x7000 (room loops copy their range here); for type 0x6000 the D_800E55C0_monkeys index (Monkey_Draw / Monkey_StartFly pass curMonkey->id via Sound_StartLoop)
    s16 playing;                        // 1 while the handle plays, 0 after it is stopped or failed to start
    s16 slot;                           // own index in the table; -1 = free
    s16 quietStart;                     // 1 = Sound_PlayLooped(1, ...) started it through Snd_PlaySEEx at volume 1/1 (of 0x1000), and Sound_SetLoopsAudible(1) leaves its volume alone; only plain (type 0) ids store it; 16 of the 25 files that call Sound_PlayLooped(1, ...) also call Sound_SetSEPosVolume
    s16 unk18;
    s16 unk1A;
} Unk800BF430;

extern Unk800BF430 D_800BF430_soundLoops[];
extern void Snd_StopSE_800A337C(s32);

s32 Sound_FreeLoopSlot_800881F8(s32 slot) {
    Unk800BF430 *p;
    Unk800BF430 *base;

    if (slot < 0) {
        return 0;
    }

    base = D_800BF430_soundLoops;
    p = base + slot;
    if (p->handle >= 0) {
        Snd_StopSE_800A337C(p->handle);
    }

    p->id = -1;
    p->handle = -1;
    p->playing = 0;
    p->slot = -1;
    p->quietStart = 0;
    return 0;
}
