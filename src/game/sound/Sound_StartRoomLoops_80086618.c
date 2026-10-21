#include "ctx.h"
#include "game.h"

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
    s32 posPtr;                         // position the sound follows (type 0x7000)
} Unk800BF430;

typedef struct Rec {
    s16 id;                             // sound id; the list ends at a negative id
    s16 type;                           // type bits ORed into id (the table is edited in place)
    s16 posX;                           // copied to the loop entry posX
    s16 posY;                           // copied to the loop entry posY
    s16 posZ;                           // copied to the loop entry posZ
    s16 range;                          // copied to both the entry's rangeOrMonkey (+0x10) and rangeXY (+0xA)
    s16 offsetY;                        // copied to the entry offsetY
    s16 rangeYZ;                        // type 0x3000: cutoff distance measured in the Y-Z plane from (posY - offsetY, posZ), i.e. from a line along X; full volume within 0x800, fading linearly to silent at this distance, silent beyond it
} Rec;

typedef struct {
    Rec *loops;                         // the room's loop record list, ended by id < 0; NULL = none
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
extern void printf(char *, s32);
extern void Sound_ClearFrameSE_80088650(void);

s32 Sound_StartRoomLoops_80086618(void) {
    Unk800BF430 *e;
    Rec *tbl;
    s16 i;

    for (i = 0; i < 0x18; i++) {
        e = &D_800BF430_soundLoops[i];
        if ((s16)(e->id & 0xF000) == 0x5000) {
            continue;
        }

        if (e->id < 0) {
            continue;
        }

        if (e->handle >= 0) {
            Snd_StopSE_800A337C(e->handle);
        }

        if ((s16)(e->id & 0xF000) == 0x7000) {
            e->id = -1;
            e->handle = -1;
            e->playing = 0;
            e->slot = -1;
            e->quietStart = 0;
        } else {
            Sound_ReleaseLoopSlot_800882E4(e->id, e->handle);
        }
    }

    tbl = D_800B2A70_roomSoundLoops[D_800EC410_game.room].loops;
    if (tbl == 0) {
        return 0;
    }

    for (i = 0; tbl[i].id >= 0; i++) {
        tbl[i].id |= tbl[i].type;
        e = Sound_AllocLoopSlot_800882A8();
        if (e == 0) {
            printf(D_800A62E0_strSndLoopGetErrorLoop, tbl[i].id);
            continue;
        }

        e->handle = Sound_PlayLooped_800879B8(1, tbl[i].id);
        e->id = tbl[i].id;
        e->posX = tbl[i].posX;
        e->posY = tbl[i].posY;
        e->posZ = tbl[i].posZ;
        e->rangeXY = tbl[i].range;
        e->offsetY = tbl[i].offsetY;
        e->rangeYZ = tbl[i].rangeYZ;
        e->rangeOrMonkey = tbl[i].range;
        e->posPtr = 0;

        if (e->handle >= 0) {
            e->playing = 1;
        } else {
            e->playing = 0;
        }
    }

    Sound_ClearFrameSE_80088650();
    return 0;
}
