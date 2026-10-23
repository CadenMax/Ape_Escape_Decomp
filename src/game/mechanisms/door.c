// door.c: the doors and rising boxes (the swing door: setup, update, its box rotated by direction and its
// model angle; the surface sound of a room object; whether the player, the RC car or a caught monkey is in a
// box; the box that rises on an actor; the count-rise box; the slide door), 0x8008E6A0-0x8008FD08,
// SwingDoor_Init .. SlideDoor_Move in address order. One of the developers' original files, recovered from
// the link layout: nop padding closes the text on both sides (3 words after MessageWindow_DrawFrame, 2 before
// Mechanism_Trigger at 0x8008FD10); its rodata (jump tables, from jtbl_800A6560) is its own and ends in 8
// bytes of padding before jtbl_800A6650 (build/tu-map/main.tsv). The map rates this row "medium": a
// 16-aligned function start inside it (SlideDoor_Init, where the name family changes) has no data on either
// side to rule a hidden boundary in or out. The file name is ours, from SwingDoor / SlideDoor; no string
// names it. One setting builds the whole file: GCC 2.8.1 -O2 -G0 -mhard-float (the loop-invariant hoisting
// pin) with GNU as (tools/compiler_assignments.json).
#include "ctx.h"
#include "game.h"
#include "roomobj.h"
#include "monkey.h"
#include "rccar.h"
#include "roommodel.h"

// A sound position (Sound_PlaySEAt_80087AF8, Sound_SetSEPosVolume_80087C0C).
typedef struct {
    u16 x, y, z;
} SoundPos;

// A position as three ints (the player's, the RC car's, a monkey's).
typedef struct {
    int x, y, z;
} Position;

// A Mechanism (include/roomobj.h) as SwingDoor_SetModelAngle reads it.
typedef struct SwingDoorMech {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    u16 angle;                          // swing angle, 0 .. 0x400
    s16 unk8;
} SwingDoorMech;

// A rotation as three s16 (RotMatrixZYX).
typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

// A Mechanism (include/roomobj.h) as the count-rise box reads it.
typedef struct {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state: 3 at baseY, 5 raised, 0 past sizeY (hidden)
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    u16 counter;                        // Mechanism_CountRiseInit: 0, or sizeY when mode != 0
    s16 unk8;
    s16 unkA;
    s16 mode;                           // Mechanism_CountRiseInit: 0 starts at baseY (state 3), else hidden (state 0)
    s16 entry1;                         // first linked entry; its count raises the box
    s16 entry2;                         // second linked entry
    s16 loopSE;                         // looped SE 0x7F handle, -1 = none
} CountRiseMech;

extern Game D_800EC410_game;
extern VECTOR D_800EC2C4_playerPosX;
extern RCCar D_800F5AE0_rcCar;
extern Monkey D_800E55C0_monkeys[];
extern RoomModel *D_800B4E24_roomModels;

s32 RoomObj_PlaySurfaceSE_8008EBC4(RoomObj *obj);
s32 Mechanism_ActorInBox_8008EC38(void *bounds, s16 unused, s16 *extent);
int Mechanism_PointInBox_8008ED50(Position *position, RoomObj *bounds, int unused, short *extent);
s32 SwingDoor_RotateBox_8008EDDC(RoomObj *box, s16 dir, s16 mode);
s32 SwingDoor_SetModelAngle_8008F3E8(SwingDoorMech *e, s32 modelIdx);
s32 SlideDoor_Move_8008FBB0(RoomObj *obj, s16 dir, s16 step);
extern s32 RoomObj_SurfaceSoundId_8005BBB8(s32);
extern void Sound_PlaySE_800878D0(s32);
extern void Sound_PlaySEAt_80087AF8(s32, SoundPos *);
extern int abs(int);
extern void RotMatrixZYX(Vec3s *, s32);
extern s32 Sound_PlayLooped_800879B8(s16, s16);
extern void Sound_StopSE_80088144(s32, s16);
extern void Sound_SetSEPosVolume_80087C0C(s32, s16, s32, SoundPos *);

// ---- Swing door ----------------------------------------------------------

s32 SwingDoor_Init_8008E6A0(Mechanism *e) {
    RoomObj *obj;

    obj = &D_800EC410_game.roomObjs[e->roomObj];
    obj->sizeX /= 2;
    obj->sizeZ /= 2;

    switch (e->unk8) {
    case 0:
        obj->x -= obj->sizeX;
        obj->z += obj->sizeZ;
        obj->baseX = obj->x - obj->sizeX;
        obj->baseZ = obj->z;
        e->unkE = obj->sizeX * 4;
        e->unk10 = obj->sizeZ + 0x600;
        break;
    case 7:
        obj->x -= obj->sizeX;
        obj->z += obj->sizeZ;
        obj->baseX = obj->x;
        obj->baseZ = obj->z + obj->sizeZ;
        e->unkE = obj->sizeX + 0x600;
        e->unk10 = obj->sizeZ * 4;
        break;
    case 1:
        obj->x += obj->sizeX;
        obj->z += obj->sizeZ;
        obj->baseX = obj->x + obj->sizeX;
        obj->baseZ = obj->z;
        e->unkE = obj->sizeX * 4;
        e->unk10 = obj->sizeZ + 0x600;
        break;
    case 2:
        obj->x += obj->sizeX;
        obj->z += obj->sizeZ;
        obj->baseX = obj->x;
        obj->baseZ = obj->z + obj->sizeZ;
        e->unkE = obj->sizeX + 0x600;
        e->unk10 = obj->sizeZ * 4;
        break;
    case 4:
        obj->x += obj->sizeX;
        obj->z -= obj->sizeZ;
        obj->baseX = obj->x + obj->sizeX;
        obj->baseZ = obj->z;
        e->unkE = obj->sizeX * 4;
        e->unk10 = obj->sizeZ + 0x600;
        break;
    case 3:
        obj->x += obj->sizeX;
        obj->z -= obj->sizeZ;
        obj->baseX = obj->x;
        obj->baseZ = obj->z - obj->sizeZ;
        e->unkE = obj->sizeX + 0x600;
        e->unk10 = obj->sizeZ * 4;
        break;
    case 5:
        obj->x -= obj->sizeX;
        obj->z -= obj->sizeZ;
        obj->baseX = obj->x - obj->sizeX;
        obj->baseZ = obj->z;
        e->unkE = obj->sizeX * 4;
        e->unk10 = obj->sizeZ + 0x600;
        break;
    case 6:
        obj->x -= obj->sizeX;
        obj->z -= obj->sizeZ;
        obj->baseX = obj->x;
        obj->baseZ = obj->z - obj->sizeZ;
        e->unkE = obj->sizeX + 0x600;
        e->unk10 = obj->sizeZ * 4;
        break;
    }

    obj->baseY = obj->y;
    // unk6 is the swing angle (0 .. 0x400); unkE/unk10 are the x/z half-extents of the area Mechanism_ActorInBox_8008EC38 tests (type 1); unkC != 0 starts it swung (unk6 = 0x400)
    if (e->type == 1) {
        if (e->unkC != 0) {
            obj->flags |= 0x8000;
            e->state = 0;
            e->unk6 = 0x400;
            SwingDoor_SetModelAngle_8008F3E8((SwingDoorMech *)e, obj->model);
        } else {
            e->state = 3;
            e->unk6 = 0;
        }
    } else if (e->unkC == 0) {
        e->state = 4;
        e->unk6 = 0;
    } else {
        SwingDoor_RotateBox_8008EDDC(obj, e->unk8, 2);
        e->state = 1;
        e->unk6 = 0x400;
        SwingDoor_SetModelAngle_8008F3E8((SwingDoorMech *)e, obj->model);
    }

    return 0;
}

s32 SwingDoor_Update_8008E9EC(Mechanism *e) {
    RoomObj *obj;

    obj = &D_800EC410_game.roomObjs[e->roomObj];
    // type 1 states: 3 at rest, waits for an actor in the unkE/unk10 area; 5 swinging (unk6 += 0x20); 0 swung, waits for the area to empty; 2 swinging back. Other types: 4 at rest, 1 swung; Mechanism_Trigger_8008FD10 type 101 moves them
    switch (e->state) {
    case 3:
        if (Mechanism_ActorInBox_8008EC38(obj, 0, &e->unkE) != 0) {
            obj->flags |= 0x8000;
            e->state = 5;
        }
        break;
    case 5:
        SwingDoor_SetModelAngle_8008F3E8((SwingDoorMech *)e, obj->model);
        e->unk6 += 0x20;
        if (e->unk6 == 0xC0) {
            RoomObj_PlaySurfaceSE_8008EBC4(obj);
        }

        if (e->unk6 > 0x400) {
            SwingDoor_RotateBox_8008EDDC(obj, e->unk8, 2);

            if (e->type == 1) {
                e->state = 0;
            } else {
                e->state = 1;
            }
        }
        break;
    case 0:
        if (Mechanism_ActorInBox_8008EC38(obj, 0, &e->unkE) == 0) {
            obj->flags |= 0x8000;
            e->state = 2;
        }
        break;
    case 2:
        SwingDoor_SetModelAngle_8008F3E8((SwingDoorMech *)e, obj->model);
        e->unk6 -= 0x20;
        if (e->unk6 == 0x340) {
            RoomObj_PlaySurfaceSE_8008EBC4(obj);
        }

        if (e->unk6 < 0) {
            SwingDoor_RotateBox_8008EDDC(obj, e->unk8, 5);

            if (e->type == 1) {
                e->state = 3;
            } else {
                e->state = 4;
            }

            e->unk6 = 0;
            obj->flags &= 0x7FFF;
        }
        break;
    case 1:
    case 4:
        break;
    }

    return 0;
}

s32 RoomObj_PlaySurfaceSE_8008EBC4(RoomObj *obj) {
    s32 se;

    se = RoomObj_SurfaceSoundId_8005BBB8(obj->surface);
    if (se >= 0) {
        if (D_800EC410_game.freezeFlags & 1) {
            Sound_PlaySE_800878D0(se);
        } else {
            Sound_PlaySEAt_80087AF8(se, (SoundPos *)obj);
        }
    }

    return 0;
}

s32 Mechanism_ActorInBox_8008EC38(void *bounds, s16 unused, s16 *extent) {
    s32 i;

    if (Mechanism_PointInBox_8008ED50((Position *)&D_800EC2C4_playerPosX, bounds, unused, extent) != 0) {
        return 1;
    }

    if (D_800F5AE0_rcCar.active != 0) {
        if (Mechanism_PointInBox_8008ED50((Position *)&D_800F5AE0_rcCar.posX, bounds, unused, extent) != 0) {
            return 1;
        }
    }

    for (i = 0; i < 8; i++) {
        if (D_800E55C0_monkeys[i].state == 4) {
            if (Mechanism_PointInBox_8008ED50((Position *)&D_800E55C0_monkeys[i].posX, bounds, unused, extent) != 0) {
                return 1;
            }
        }
    }

    return 0;
}

int Mechanism_PointInBox_8008ED50(Position *position, RoomObj *bounds, int unused, short *extent)
{
    if (extent[1] > abs(position->z - bounds->baseZ)) {
        if (extent[0] > abs(position->x - bounds->baseX)) {
            if (position->y < bounds->baseY + bounds->sizeY &&
                position->y > bounds->baseY - bounds->sizeY) {
                return 1;
            }
        }
    }

    return 0;
}

// Also called by Mechanism_Trigger_8008FD10 for entry type 101 (0x65).
s32 SwingDoor_RotateBox_8008EDDC(RoomObj *box, s16 dir, s16 mode) {
    s32 x;
    s32 z;
    s32 w;
    s32 d;

    x = box->x;
    z = box->z;
    w = box->sizeX;
    d = box->sizeZ;
    box->flags &= 0x7FFF;

    switch (dir) {
    case 0:
        if (mode == 2) {
            box->x = x + w - d;
            box->z = z - w - d;
        } else {
            box->x = x - d + w;
            box->z = z + d + w;
        }
        break;
    case 7:
        if (mode == 2) {
            box->x = x + d + w;
            box->z = z - d + w;
        } else {
            box->x = x - w - d;
            box->z = z + w - d;
        }
        break;
    case 1:
        if (mode == 2) {
            box->x = x - w + d;
            box->z = z - w - d;
        } else {
            box->x = x + d - w;
            box->z = z + d + w;
        }
        break;
    case 2:
        if (mode == 2) {
            box->x = x - d - w;
            box->z = z - d + w;
        } else {
            box->x = x + w + d;
            box->z = z + w - d;
        }
        break;
    case 4:
        if (mode == 2) {
            box->x = x - w + d;
            box->z = z + w + d;
        } else {
            box->x = x + d - w;
            box->z = z - d - w;
        }
        break;
    case 3:
        if (mode == 2) {
            box->x = x - d - w;
            box->z = z + d - w;
        } else {
            box->x = x + w + d;
            box->z = z - w + d;
        }
        break;
    case 5:
        if (mode == 2) {
            box->x = x + w - d;
            box->z = z + w + d;
        } else {
            box->x = x - d + w;
            box->z = z - d - w;
        }
        break;
    case 6:
        if (mode == 2) {
            box->x = x + d + w;
            box->z = z + d - w;
        } else {
            box->x = x - w - d;
            box->z = z - w + d;
        }
        break;
    }

    box->sizeX = d;
    box->sizeZ = w;
    return 0;
}

// ---- Rising boxes --------------------------------------------------------

s32 RiseOnActor_Init_8008F040(Mechanism *e) {
    RoomObj *obj;
    s16 t;

    obj = &D_800EC410_game.roomObjs[e->roomObj];
    obj->baseX = obj->x;
    obj->baseY = obj->y;
    obj->baseZ = obj->z;
    // unk6 is how far it has risen (0 .. sizeY, 0x20 per frame). Type 1: unkE/unk10 are the x/z half-extents of the area Mechanism_ActorInBox_8008EC38 tests, unkC != 0 starts it in state 0 with unk6 = sizeY. Other types: unkC != 0 starts it risen (state 1, box and model moved up by sizeY: y -= sizeY, y grows down; model hidden)
    if (e->type == 1) {
        t = e->unk8;
        if (t == 0xA || t == 0xC) {
            e->unkE = obj->sizeX * 2;
            e->unk10 = obj->sizeZ + 0x400;
        } else {
            e->unkE = obj->sizeX + 0x400;
            e->unk10 = obj->sizeZ * 2;
        }

        if (e->unkC != 0) {
            e->state = 0;
            e->unk6 = obj->sizeY;
        } else {
            e->state = 3;
            e->unk6 = 0;
        }
    } else if (e->unkC == 0) {
        e->state = 4;
        e->unk6 = 0;
    } else {
        e->state = 1;
        e->unk6 = obj->sizeY;

        if (obj->model >= 0) {
            D_800B4E24_roomModels[obj->model].posY -= obj->sizeY;
        }

        obj->y -= obj->sizeY;

        if (obj->model >= 0) {
            D_800B4E24_roomModels[obj->model].areaMask = 0;
        }
    }

    return 0;
}

s32 RiseOnActor_Update_8008F19C(Mechanism *e) {
    RoomObj *obj;

    obj = &D_800EC410_game.roomObjs[e->roomObj];
    // type 1 states: 3 down, waits for an actor in the unkE/unk10 area; 5 rising (y -= 0x20; y grows down); 0 risen and hidden
    // (areaMask 0), waits for the area to empty; 2 lowering (y += 0x20). Other types: 4 down, 1 risen, and this handler never leaves 1/4
    switch (e->state) {
    case 3:
        if (Mechanism_ActorInBox_8008EC38(obj, 1, &e->unkE) != 0) {
            e->state = 5;
        }
        break;
    case 5:
        e->unk6 += 0x20;
        if (e->unk6 == 0x80) {
            RoomObj_PlaySurfaceSE_8008EBC4(obj);
        }

        if (e->unk6 > obj->sizeY) {
            e->unk6 = obj->sizeY;

            if (e->type == 1) {
                e->state = 0;
            } else {
                e->state = 1;
            }

            if (obj->model >= 0) {
                D_800B4E24_roomModels[obj->model].areaMask = 0;
            }
        } else {
            obj->y -= 0x20;

            if (obj->model >= 0) {
                D_800B4E24_roomModels[obj->model].posY -= 0x20;
            }
        }
        break;
    case 0:
        if (Mechanism_ActorInBox_8008EC38(obj, 1, &e->unkE) == 0) {
            e->state = 2;

            if (obj->model >= 0) {
                D_800B4E24_roomModels[obj->model].areaMask = 0xFFFF;
            }
        }
        break;
    case 2:
        e->unk6 -= 0x20;
        if (e->unk6 == (obj->sizeY / 32 - 4) * 32) {
            RoomObj_PlaySurfaceSE_8008EBC4(obj);
        }

        if (e->unk6 < 0) {
            e->unk6 = 0;

            if (e->type == 1) {
                e->state = 3;
            } else {
                e->state = 4;
            }
        } else {
            obj->y += 0x20;

            if (obj->model >= 0) {
                D_800B4E24_roomModels[obj->model].posY += 0x20;
            }
        }
        break;
    case 1:
    case 4:
        break;
    }

    return 0;
}

// Turns the model by angle: about y for types 1/0x65, about x or z for types 3/0x14. Its only callers are SwingDoor_Init_8008E6A0 and SwingDoor_Update_8008E9EC.
s32 SwingDoor_SetModelAngle_8008F3E8(SwingDoorMech *e, s32 modelIdx) {
    Vec3s rot;
    s32 kind;
    s32 val;

    kind = *D_800B4E24_roomModels[modelIdx].model & 0xF;
    if (kind != 3) {
        return 0;
    }

    // unk8: for types 1/0x65 the direction 0-7 (bit 0 picks the sign); for types 3/0x14 sub-types 0x3C-0x3F pick the axis and sign
    switch (e->type) {
    case 1:
    case 0x65:
        rot.z = 0;
        rot.x = 0;

        if (e->unk8 & 1) {
            val = e->angle;
        } else {
            val = -(s16) e->angle;
        }

        rot.y = val;
        break;
    case 3:
    case 0x14:
        if (((e->unk8 - 0x3C) & 1) == 0) {
            rot.z = 0;
            rot.y = 0;

            if (e->unk8 == 0x3C) {
                val = e->angle;
            } else {
                val = -(s16) e->angle;
            }

            rot.x = val;
        } else {
            rot.x = 0;
            rot.y = 0;

            if (e->unk8 == 0x3D) {
                val = -(s16) e->angle;
            } else {
                val = e->angle;
            }

            rot.z = val;
        }
        break;
    default:
        return 0;
    }

    RotMatrixZYX(&rot, D_800B4E24_roomModels[modelIdx].rotOrMtx);
    return 0;
}

// Mechanism init paired with Mechanism_CountRiseUpdate_8008F61C (bns 037800/042800/044800): records the base position, sets both linked entries' unk6 to sizeY, state 3 or 0 by mode, clears the sound handle.
int Mechanism_CountRiseInit_8008F548(CountRiseMech *task)
{
    RoomObj *object = &D_800EC410_game.roomObjs[task->roomObj];
    short x = object->x;
    short y = object->y;
    short z = object->z;
    object->baseX = x;
    object->baseY = y;
    object->baseZ = z;

    if (task->entry1 >= 0) {
        Mechanism *entry = &D_800EC410_game.mechanisms[task->entry1];
        entry->unk6 = object->sizeY;
    }

    if (task->entry2 >= 0) {
        Mechanism *entry = &D_800EC410_game.mechanisms[task->entry2];
        entry->unk6 = object->sizeY;
    }

    if (task->mode == 0) {
        task->state = 3;
        task->counter = 0;
    } else {
        task->state = 0;
        task->counter = object->sizeY;
    }

    task->loopSE = -1;
    return 0;
}

// Mechanism update: raises the box and model to baseY - (sum of the two linked entries' count), loop SE 0x7F while the sum is > 0 and the surface SE (RoomObj_SurfaceSoundId_8005BBB8) when it returns to 0; hides the model once the sum passes sizeY.
s32 Mechanism_CountRiseUpdate_8008F61C(CountRiseMech *entry) {
    RoomObj *obj;
    Mechanism *e;
    s32 idx0;
    s32 idx1;
    s32 idx2;
    s32 idx3;
    s32 idx4;
    s32 sum;
    s32 sfx;

    sum = 0;
    obj = &D_800EC410_game.roomObjs[entry->roomObj];
    idx0 = entry->entry1;
    if (idx0 >= 0) {
        e = &D_800EC410_game.mechanisms[idx0];
        sum = e->unk16;
    }

    idx1 = entry->entry2;
    if (idx1 >= 0) {
        e = &D_800EC410_game.mechanisms[idx1];
        sum += e->unk16;
    }

    if (obj->sizeY < sum) {
        idx2 = obj->model;
        if (idx2 >= 0) {
            D_800B4E24_roomModels[idx2].areaMask = 0;
        }

        entry->state = 0;
    } else if (sum <= 0) {
        if (entry->state == 5) {
            sfx = RoomObj_SurfaceSoundId_8005BBB8(obj->surface);
            if (sfx >= 0) {
                Sound_PlaySEAt_80087AF8(sfx, (SoundPos *)obj);
            }
        }

        entry->state = 3;
    } else {
        idx3 = obj->model;
        if (idx3 >= 0) {
            D_800B4E24_roomModels[idx3].areaMask = 0xFFFF;
        }

        entry->state = 5;
    }

    if (sum > 0) {
        if (entry->loopSE < 0) {
            entry->loopSE = Sound_PlayLooped_800879B8(1, 0x7F);
        } else {
            Sound_SetSEPosVolume_80087C0C(0x7F, entry->loopSE, 0x1800, (SoundPos *)&obj->baseX);
        }
    } else {
        if (entry->loopSE >= 0) {
            Sound_StopSE_80088144(0x7F, entry->loopSE);
            entry->loopSE = -1;
        }
    }

    idx4 = obj->model;
    obj->y = obj->baseY - sum;

    if (idx4 >= 0) {
        D_800B4E24_roomModels[idx4].posY = obj->baseY - sum;
    }

    return 0;
}

// ---- Slide door ----------------------------------------------------------

s32 SlideDoor_Init_8008F800(Mechanism *e) {
    RoomObj *obj;

    obj = &D_800EC410_game.roomObjs[e->roomObj];
    obj->baseX = obj->x;
    obj->baseY = obj->y;
    obj->baseZ = obj->z;
    // unk12 is the slide distance (2 x the size along direction unk8), unk6 how far it has slid; unkE/unk10 are the x/z half-extents of the area Mechanism_ActorInBox_8008EC38 tests (type 1). Type 1 starts in state 3; other types with unkC != 0 start slid (state 1, moved by unk12, model hidden)
    switch (e->unk8) {
    case 0:
    case 5:
        obj->baseX -= obj->sizeX;
        e->unkE = obj->sizeX * 2;
        e->unk10 = obj->sizeZ + 0x400;
        e->unk12 = obj->sizeX * 2;
        break;
    case 1:
    case 4:
        obj->baseX += obj->sizeX;
        e->unkE = obj->sizeX * 2;
        e->unk10 = obj->sizeZ + 0x400;
        e->unk12 = obj->sizeX * 2;
        break;
    case 2:
    case 7:
        obj->baseZ += obj->sizeZ;
        e->unkE = obj->sizeX + 0x400;
        e->unk10 = obj->sizeZ * 2;
        e->unk12 = obj->sizeZ * 2;
        break;
    case 3:
    case 6:
        obj->baseZ -= obj->sizeZ;
        e->unkE = obj->sizeX + 0x400;
        e->unk10 = obj->sizeZ * 2;
        e->unk12 = obj->sizeZ * 2;
        break;
    }

    if (e->type == 1) {
        e->state = 3;
        e->unk6 = 0;
    } else if (e->unkC == 0) {
        e->state = 4;
        e->unk6 = 0;
    } else {
        e->state = 1;

        if (obj->model >= 0) {
            D_800B4E24_roomModels[obj->model].areaMask = 0;
        }

        e->unk6 = e->unk12;
        SlideDoor_Move_8008FBB0(obj, e->unk8, e->unk12);
    }

    return 0;
}

s32 SlideDoor_Update_8008F9B4(Mechanism *e) {
    RoomObj *obj;

    obj = &D_800EC410_game.roomObjs[e->roomObj];
    // type 1 states: 3 at rest, waits for an actor in the unkE/unk10 area; 5 sliding (unk6 += 0x20 up to unk12); 0 slid, waits for the area to empty; 2 sliding back. Other types: 4 at rest, 1 slid, and this handler never leaves 1/4
    switch (e->state) {
    case 3:
        if (Mechanism_ActorInBox_8008EC38(obj, 2, &e->unkE) != 0) {
            e->state = 5;
        }
        break;
    case 5:
        e->unk6 += 0x20;
        if (e->unk6 == 0x40) {
            RoomObj_PlaySurfaceSE_8008EBC4(obj);
        }

        if (e->unk6 > e->unk12) {
            e->unk6 = e->unk12;

            if (e->type == 1) {
                e->state = 0;
            } else {
                e->state = 1;
            }

            if (obj->model >= 0) {
                D_800B4E24_roomModels[obj->model].areaMask = 0;
            }
        } else {
            SlideDoor_Move_8008FBB0(obj, e->unk8, 0x20);
        }
        break;
    case 0:
        if (Mechanism_ActorInBox_8008EC38(obj, 2, &e->unkE) == 0) {
            e->state = 2;

            if (obj->model >= 0) {
                D_800B4E24_roomModels[obj->model].areaMask = 0xFFFF;
            }
        }
        break;
    case 2:
        e->unk6 -= 0x20;
        if (e->unk6 == (e->unk12 / 32 - 2) * 32) {
            RoomObj_PlaySurfaceSE_8008EBC4(obj);
        }

        if (e->unk6 < 0) {
            e->unk6 = 0;

            if (e->type == 1) {
                e->state = 3;
            } else {
                e->state = 4;
            }
        } else {
            SlideDoor_Move_8008FBB0(obj, e->unk8, -0x20);
        }
        break;
    case 1:
    case 4:
        break;
    }

    return 0;
}

s32 SlideDoor_Move_8008FBB0(RoomObj *obj, s16 dir, s16 step) {
    if (obj->model < 0) {
        return 0;
    }

    if (dir >= 8 && dir <= 15) {
        obj->y += step;
        D_800B4E24_roomModels[obj->model].posY += step;
    }

    switch (dir) {
    case 0:
    case 5:
    case 8:
    case 13:
        obj->x += step;
        D_800B4E24_roomModels[obj->model].posX += step;
        break;
    case 1:
    case 4:
    case 9:
    case 12:
        obj->x -= step;
        D_800B4E24_roomModels[obj->model].posX -= step;
        break;
    case 2:
    case 7:
    case 10:
    case 15:
        obj->z -= step;
        D_800B4E24_roomModels[obj->model].posZ -= step;
        break;
    case 3:
    case 6:
    case 11:
    case 14:
        obj->z += step;
        D_800B4E24_roomModels[obj->model].posZ += step;
        break;
    }

    return 0;
}
