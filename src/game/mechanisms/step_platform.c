// step_platform.c: the mechanisms that move a box in steps when something rides it (the step platform and
// its three variants, starting a move, riding and resetting a chain of them, carrying a linked entry and the
// riders along, and the monkeys-on-box test), 0x800944C0-0x80094FFC, StepPlatform_Update ..
// Mechanism_MonkeyOnBox in address order. One of the developers' original files, recovered from the link
// layout: nop padding closes the text on both sides (1 word after RoomObj_ContainsPointMargin, 1 before
// Transition_ArrivalInit at 0x80095000); no data of its own (build/tu-map/main.tsv). The file name is ours,
// from StepPlatform_Update; no string names it.
#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"
#include "player.h"
#include "rccar.h"
#include "monkey.h"

// A Mechanism (include/roomobj.h) as the step platforms read it.
typedef struct StepPlatformMech {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 riderLatch;                     // set 1 when a run starts and a run starts only while it is 0; StepLift_Update clears it when the player floorObj < 0, func_8009476C when nothing rides the box or chain; set at the end of a run to whether the player stands on it
    s16 unk8;
    s16 linked;                         // linked spawn entry (-1 = none): moved with StepLift, ridden chain / carried entry in the others
    s16 steps;                          // run ends when the box's unk32 step counter reaches steps * 2 (+1)
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
} StepPlatformMech;

// A position as three s16.
typedef struct Vec3s16 {
    s16 x;
    s16 y;
    s16 z;
} Vec3s16;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;
extern Player D_800EC2A0_player;
extern RCCar D_800F5AE0_rcCar;
extern Monkey D_800E55C0_monkeys[8];

s32 Mechanism_StartMove_80094A9C(s16 idx, s16 state);
s32 Mechanism_ChainRidden_80094B28(s32 idx);
s32 Mechanism_CarryLinked_80094C4C(s16 idx, Vec3s16 *pos, Vec3s16 *prevPos);
s32 Mechanism_MoveWithRiders_80094CF0(s32 idx, s16 deltaX, s16 deltaY, s16 deltaZ);
s32 Mechanism_MonkeyOnBox_80094F3C(RoomObj *box);
extern void Sound_PlaySEAt_80087AF8(s32, RoomObj *);
extern s32 RoomObj_ContainsPoint_800909FC(RoomObj *, s32, s32, s32);
extern void Camera_MoveCurrent_800476B0(s16, s16, s16);

// ---- Step platforms ------------------------------------------------------

// StepLift: unk10 is the carried entry and unk12/14/16 the box's last x/y/z; func_8009476C keeps the last x/y/z in unkE/10/12; func_80094930 starts in state unk14 and hides the model when unk8 is 0
s32 StepPlatform_Update_800944C0(StepPlatformMech *a) {
    RoomObj *e;

    e = &D_800EC410_game.roomObjs[a->roomObj];

    switch (a->state) {
    case 0:
        if (D_800EC2A0_player.floorObj == a->roomObj || Mechanism_MonkeyOnBox_80094F3C(e) != 0) {
            if (a->riderLatch == 0) {
                e->flags = (e->flags & 0xFFF0) | 2;
                a->riderLatch = 1;
                a->state = 1;
                a->unk12 = e->x;
                a->unk14 = e->y;
                a->unk16 = e->z;
                Sound_PlaySEAt_80087AF8(0x9C, e);

                if (a->linked >= 0) {
                    Mechanism_StartMove_80094A9C(a->linked, 1);
                }
                break;
            }
        }

        if (D_800EC2A0_player.floorObj < 0 && a->riderLatch != 0) {
            a->riderLatch = 0;
        }
        break;
    case 1:
        if (a->unk10 >= 0) {
            Mechanism_CarryLinked_80094C4C(a->unk10, (Vec3s16 *)e, (Vec3s16 *)&a->unk12);
        }

        if (e->unk32 < a->steps * 2 + 1) {
            break;
        }

        e->flags = (e->flags & 0xFFF0) | 1;
        a->state = 2;
        Sound_PlaySEAt_80087AF8(0x9C, e);
        a->riderLatch = D_800EC2A0_player.floorObj == a->roomObj;
        break;
    case 2:
        if (D_800EC2A0_player.floorObj == a->roomObj || Mechanism_MonkeyOnBox_80094F3C(e) != 0) {
            if (a->riderLatch == 0) {
                e->flags = (e->flags & 0xFFF0) | 2;
                a->state = 3;
                a->riderLatch = 1;
                a->unk12 = e->x;
                a->unk14 = e->y;
                a->unk16 = e->z;
                Sound_PlaySEAt_80087AF8(0x9C, e);

                if (a->linked >= 0) {
                    Mechanism_StartMove_80094A9C(a->linked, 3);
                }
                break;
            }
        }

        if (D_800EC2A0_player.floorObj < 0 && a->riderLatch != 0) {
            a->riderLatch = 0;
        }
        break;
    case 3:
        if (a->unk10 >= 0) {
            Mechanism_CarryLinked_80094C4C(a->unk10, (Vec3s16 *)e, (Vec3s16 *)&a->unk12);
        }

        if (e->unk32 != 1) {
            break;
        }

        e->flags = (e->flags & 0xFFF0) | 1;
        a->state = 0;
        Sound_PlaySEAt_80087AF8(0x9C, e);
        a->riderLatch = D_800EC2A0_player.floorObj == a->roomObj;
        break;
    }

    return 0;
}

s32 func_8009476C(StepPlatformMech *a) {
    RoomObj *e;
    s32 r;

    e = &D_800EC410_game.roomObjs[a->roomObj];

    switch (a->state) {
    case 0:
        r = Mechanism_ChainRidden_80094B28(a->linked);

        if (a->riderLatch == 0) {
            if (D_800EC2A0_player.floorObj == a->roomObj || Mechanism_MonkeyOnBox_80094F3C(e) != 0 || r != 0) {
                e->flags = (e->flags & 0xFFF0) | 2;
                a->riderLatch = 1;
                a->state = 1;
                a->unkE = e->x;
                a->unk10 = e->y;
                a->unk12 = e->z;
                Sound_PlaySEAt_80087AF8(0x9C, e);
                break;
            }
        }

        if (D_800EC2A0_player.floorObj != a->roomObj && r == 0) {
            a->riderLatch = 0;
        }
        break;
    case 1:
        Mechanism_CarryLinked_80094C4C(a->linked, (Vec3s16 *)e, (Vec3s16 *)&a->unkE);

        if (e->unk32 < a->steps * 2 + 1) {
            break;
        }

        e->flags = (e->flags & 0xFFF0) | 1;
        a->state = 0;
        Sound_PlaySEAt_80087AF8(0x9C, e);

        if (a->linked >= 0) {
            r = Mechanism_ChainRidden_80094B28(a->linked);
        }

        if (D_800EC2A0_player.floorObj != a->roomObj && r == 0) {
            a->riderLatch = 0;
        } else {
            a->riderLatch = 1;
        }
        break;
    }

    return 0;
}

s32 func_80094930(StepPlatformMech *a) {
    RoomObj *e;

    e = &D_800EC410_game.roomObjs[a->roomObj];
    e->flags = (e->flags & 0xFFF0) | 1;
    a->riderLatch = 0;
    a->state = a->unk14;

    if (a->unk8 == 0 && e->model >= 0) {
        D_800B4E24_roomModels[e->model].areaMask = 0;
    }

    if (a->unk14 == 1) {
        if (e->model >= 0) {
            D_800B4E24_roomModels[e->model].areaMask = 0xFFFF;
        }

        e->flags = (e->flags & 0xFFF0) | 2;
    }

    return 0;
}

s32 func_800949F8(StepPlatformMech *a) {
    RoomObj *e;

    e = &D_800EC410_game.roomObjs[a->roomObj];

    if (a->state == 1) {
        Mechanism_CarryLinked_80094C4C(a->linked, (Vec3s16 *)e, (Vec3s16 *)&a->unkE);

        if (e->unk32 >= a->steps * 2) {
            e->flags = (e->flags & 0xFFF0) | 1;
            a->state = 2;
        }
    }

    return 0;
}

// ---- Moves, chains and riders --------------------------------------------

s32 Mechanism_StartMove_80094A9C(s16 idx, s16 state) {
    Mechanism *e;
    RoomObj *obj;

    e = &D_800EC410_game.mechanisms[idx];
    obj = &D_800EC410_game.roomObjs[e->roomObj];
    obj->flags = (obj->flags & 0xFFF0) | 2;
    e->state = state;
    // unk12/unk14/unk16 keep the box's x/y/z at the start (StepLift_Update keeps the prevPos it passes to Mechanism_CarryLinked in the same three fields)
    e->unk12 = obj->x;
    e->unk14 = obj->y;
    e->unk16 = obj->z;
    return 0;
}

s32 Mechanism_ChainRidden_80094B28(s32 idx) {
    Mechanism *e;
    s32 ret;

    if (idx >= 0) {
        e = &D_800EC410_game.mechanisms[idx];
        if (e->roomObj == D_800EC2A0_player.floorObj) {
            return 1;
        }

        // type 0xB: unkA is the next entry of the chain (-1 ends it)
        if (e->type == 0xB) {
            if (e->unkA >= 0) {
                ret = Mechanism_ChainRidden_80094B28(e->unkA);
                if (ret != 0) {
                    return 1;
                }
            }
        }
    }

    return 0;
}

s32 Mechanism_ResetChain_80094BC0(s32 idx) {
    Mechanism *e;

    if (idx < 0) {
        return 0;
    }

    e = &D_800EC410_game.mechanisms[idx];
    e->state = 0;
    // unk6 = 1 if Spike stands on this entry's box; type 0xB: unkA is the next entry of the chain
    e->unk6 = (D_800EC2A0_player.floorObj == e->roomObj);

    if (e->type != 0xB) {
        return 0;
    }

    if (e->unkA < 0) {
        return 0;
    }

    Mechanism_ResetChain_80094BC0(e->unkA);
    return 0;
}

s32 Mechanism_CarryLinked_80094C4C(s16 idx, Vec3s16 *pos, Vec3s16 *prevPos) {
    if (idx < 0) {
        return 0;
    }

    Mechanism_MoveWithRiders_80094CF0(idx, pos->x - prevPos->x, pos->y - prevPos->y, pos->z - prevPos->z);
    prevPos->x = pos->x;
    prevPos->y = pos->y;
    prevPos->z = pos->z;
    return 0;
}

s32 Mechanism_MoveWithRiders_80094CF0(s32 idx, s16 deltaX, s16 deltaY, s16 deltaZ) {
    Mechanism *e;
    RoomObj *obj;
    s16 dx;
    s16 dy;
    s16 dz;

    dx = deltaX;
    dy = deltaY;
    dz = deltaZ;

    if (idx < 0) {
        return 0;
    }

    e = &D_800EC410_game.mechanisms[idx];
    obj = &D_800EC410_game.roomObjs[e->roomObj];

    if (RoomObj_ContainsPoint_800909FC(obj, D_800EC2A0_player.posX, D_800EC2A0_player.posY, D_800EC2A0_player.posZ) != 0) {
        D_800EC2A0_player.posX += deltaX;
        D_800EC2A0_player.posY += deltaY;
        D_800EC2A0_player.posZ += deltaZ;
        Camera_MoveCurrent_800476B0(deltaX, deltaY, deltaZ);
    }

    if (D_800F5AE0_rcCar.active != 0) {
        if (RoomObj_ContainsPoint_800909FC(obj, D_800F5AE0_rcCar.posX, D_800F5AE0_rcCar.posY, D_800F5AE0_rcCar.posZ) != 0) {
            D_800F5AE0_rcCar.posX += deltaX;
            D_800F5AE0_rcCar.posY += deltaY;
            D_800F5AE0_rcCar.posZ += deltaZ;
        }
    }

    obj->x += dx;
    obj->y += dy;
    obj->z += dz;

    if (obj->model >= 0) {
        D_800B4E24_roomModels[obj->model].posX += dx;
        D_800B4E24_roomModels[obj->model].posY += dy;
        D_800B4E24_roomModels[obj->model].posZ += dz;
    }

    // type 0xB: unkA is the next entry of the chain, moved along
    if (e->type == 0xB && e->unkA >= 0) {
        Mechanism_MoveWithRiders_80094CF0(e->unkA, dx, dy, dz);
    }

    return 0;
}

s32 Mechanism_MonkeyOnBox_80094F3C(RoomObj *box) {
    s32 i;
    s32 y;

    for (i = 0; i < 8; i++) {
        if (D_800E55C0_monkeys[i].state == 4) {
            if (abs(D_800E55C0_monkeys[i].posZ - box->z) < box->sizeZ) {
                if (abs(D_800E55C0_monkeys[i].posX - box->x) < box->sizeX) {
                    y = D_800E55C0_monkeys[i].posY;
                    if (y >= box->y - box->sizeY - 0x10 && y < box->y) {
                        return 1;
                    }
                }
            }
        }
    }

    return 0;
}
