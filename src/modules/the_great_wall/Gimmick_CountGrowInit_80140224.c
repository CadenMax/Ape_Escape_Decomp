#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct {
    short type;                         // 0x00 SpawnEntry.type
    short state;
    short roomObj;                      // 0x04 SpawnEntry.roomObj
    short holdTimer;                    // hold countdown (state 1), zeroed at init
    short watchEntry;                   // spawn entry whose count drives the growth
    short threshold;                    // count at which the scale stops and holds (the scale is clamped to it); Init also writes it into the watched entry's unk6, the slot Gimmick_TouchTurnerUpdate_80090ADC uses as its turn cap (turnMax); in room 0x2B the watched entries 6/7 are the TouchTurners, and entry 6's turn drives CountGrow 8 (seen in PCSX-Redux, in-game tests round 14)
    unsigned char padC[6];
    short scale;                        // current scale value passed to GreatWall_CountGrowApply
    short loopSE;                       // Sound_PlayLooped handle for SE 0x7F, -1 = none
    short field16;
} Task;

extern Game D_800EC410_game;

int Gimmick_CountGrowInit_80140224(Task *task)
{
    RoomObj *object = &D_800EC410_game.roomObjs[task->roomObj];
    short x;
    short y;
    short z;
    SpawnEntry *entry;

    object->flags = (object->flags & 0xFFF0) | 1;
    task->state = 0;
    task->holdTimer = 0;
    task->scale = 0;
    task->loopSE = -1;
    x = object->sizeX;
    y = object->sizeY;
    z = object->sizeZ;
    object->unk32 = x;
    object->unk34 = y;
    object->unk36 = z;
    if (task->watchEntry >= 0) {
        entry = &D_800EC410_game.gimmickEntries[task->watchEntry];
        entry->unk6 = task->threshold;
    }
    return 0;
}
