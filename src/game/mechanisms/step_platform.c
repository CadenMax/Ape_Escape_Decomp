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
#include "sound.h"
#include "libc.h"
#include "camera.h"

s32 Mechanism_StartMove_80094A9C(s16 idx, s16 state);
s32 Mechanism_MoveWithRiders_80094CF0(s32 idx, s16 deltaX, s16 deltaY, s16 deltaZ);
s32 Mechanism_MonkeyOnBox_80094F3C(RoomObj *box);

// ---- Step platforms ------------------------------------------------------

// StepPlatform_Update_800944C0: unk10 is the carried entry and unk12/14/16 the box's last x/y/z; Mechanism_RiddenLinkRunUpdate_8009476C keeps the last x/y/z in unkE/10/12; Mechanism_LinkRunInit_80094930 starts in state unk14 and hides the model when unk8 is 0
// Mechanism fields as StepPlatform_Update_800944C0, Mechanism_RiddenLinkRunUpdate_8009476C, Mechanism_LinkRunInit_80094930 and Mechanism_LinkRunUpdate_800949F8 use them:
//   unk6 (riderLatch): set 1 when a run starts and a run starts only while it is 0; StepPlatform_Update_800944C0 clears it when the player floorObj < 0, Mechanism_RiddenLinkRunUpdate_8009476C when nothing rides the box or chain; set at the end of a run to whether the player stands on it
//   unkA (linked): linked spawn entry (-1 = none): moved with StepPlatform_Update_800944C0, ridden chain / carried entry in the others
//   unkC (steps): run ends when the box's unk32 step counter reaches steps * 2 (+1)
s32 StepPlatform_Update_800944C0(Mechanism *a) {
    RoomObj *e;

    e = &D_800EC410_game.roomObjs[a->roomObj];

    switch (a->state) {
    case STEPPLATFORM_AT_START:
        if (D_800EC2A0_player.floorObj == a->roomObj || Mechanism_MonkeyOnBox_80094F3C(e) != 0) {
            if (a->unk6 == 0) {
                e->flags = (e->flags & ~ROOMOBJ_MODE_MASK) | ROOMOBJ_MODE_RUN;
                a->unk6 = 1;
                a->state = STEPPLATFORM_TO_END;
                a->unk12 = e->x;
                a->unk14 = e->y;
                a->unk16 = e->z;
                Sound_PlaySEAt_80087AF8(0x9C, (Vec3u *)e);

                if (a->unkA >= 0) {
                    Mechanism_StartMove_80094A9C(a->unkA, 1);
                }
                break;
            }
        }

        if (D_800EC2A0_player.floorObj < 0 && a->unk6 != 0) {
            a->unk6 = 0;
        }
        break;
    case STEPPLATFORM_TO_END:
        if (a->unk10 >= 0) {
            Mechanism_CarryLinked_80094C4C(a->unk10, (Vec3s *)e, (Vec3s *)&a->unk12);
        }

        if (e->unk32 < a->unkC * 2 + 1) {
            break;
        }

        e->flags = (e->flags & ~ROOMOBJ_MODE_MASK) | ROOMOBJ_MODE_LINKS_ONLY;
        a->state = STEPPLATFORM_AT_END;
        Sound_PlaySEAt_80087AF8(0x9C, (Vec3u *)e);
        a->unk6 = D_800EC2A0_player.floorObj == a->roomObj;
        break;
    case STEPPLATFORM_AT_END:
        if (D_800EC2A0_player.floorObj == a->roomObj || Mechanism_MonkeyOnBox_80094F3C(e) != 0) {
            if (a->unk6 == 0) {
                e->flags = (e->flags & ~ROOMOBJ_MODE_MASK) | ROOMOBJ_MODE_RUN;
                a->state = STEPPLATFORM_TO_START;
                a->unk6 = 1;
                a->unk12 = e->x;
                a->unk14 = e->y;
                a->unk16 = e->z;
                Sound_PlaySEAt_80087AF8(0x9C, (Vec3u *)e);

                if (a->unkA >= 0) {
                    Mechanism_StartMove_80094A9C(a->unkA, 3);
                }
                break;
            }
        }

        if (D_800EC2A0_player.floorObj < 0 && a->unk6 != 0) {
            a->unk6 = 0;
        }
        break;
    case STEPPLATFORM_TO_START:
        if (a->unk10 >= 0) {
            Mechanism_CarryLinked_80094C4C(a->unk10, (Vec3s *)e, (Vec3s *)&a->unk12);
        }

        if (e->unk32 != 1) {
            break;
        }

        e->flags = (e->flags & ~ROOMOBJ_MODE_MASK) | ROOMOBJ_MODE_LINKS_ONLY;
        a->state = STEPPLATFORM_AT_START;
        Sound_PlaySEAt_80087AF8(0x9C, (Vec3u *)e);
        a->unk6 = D_800EC2A0_player.floorObj == a->roomObj;
        break;
    }

    return 0;
}

// Mechanism update (with Mechanism_DefaultInit_80090FA0 in bns 03E000/073000/0A3000): when Spike stands on the box, a
// monkey is on it or anything rides its type-0xB chain (Mechanism_ChainRidden), runs the room object's links once
// (mode 2 until unk32 reaches steps * 2 + 1), carrying the linked entry, then waits for the next ride.
s32 Mechanism_RiddenLinkRunUpdate_8009476C(Mechanism *a) {
    RoomObj *e;
    s32 r;

    e = &D_800EC410_game.roomObjs[a->roomObj];

    switch (a->state) {
    case RIDDENLINKRUN_WAIT:
        r = Mechanism_ChainRidden_80094B28(a->unkA);

        if (a->unk6 == 0) {
            if (D_800EC2A0_player.floorObj == a->roomObj || Mechanism_MonkeyOnBox_80094F3C(e) != 0 || r != 0) {
                e->flags = (e->flags & ~ROOMOBJ_MODE_MASK) | ROOMOBJ_MODE_RUN;
                a->unk6 = 1;
                a->state = RIDDENLINKRUN_RUN;
                a->unkE = e->x;
                a->unk10 = e->y;
                a->unk12 = e->z;
                Sound_PlaySEAt_80087AF8(0x9C, (Vec3u *)e);
                break;
            }
        }

        if (D_800EC2A0_player.floorObj != a->roomObj && r == 0) {
            a->unk6 = 0;
        }
        break;
    case RIDDENLINKRUN_RUN:
        Mechanism_CarryLinked_80094C4C(a->unkA, (Vec3s *)e, (Vec3s *)&a->unkE);

        if (e->unk32 < a->unkC * 2 + 1) {
            break;
        }

        e->flags = (e->flags & ~ROOMOBJ_MODE_MASK) | ROOMOBJ_MODE_LINKS_ONLY;
        a->state = RIDDENLINKRUN_WAIT;
        Sound_PlaySEAt_80087AF8(0x9C, (Vec3u *)e);

        if (a->unkA >= 0) {
            r = Mechanism_ChainRidden_80094B28(a->unkA);
        }

        if (D_800EC2A0_player.floorObj != a->roomObj && r == 0) {
            a->unk6 = 0;
        } else {
            a->unk6 = 1;
        }
        break;
    }

    return 0;
}

// Mechanism init (with Mechanism_LinkRunUpdate_800949F8 in bns 082800): links mode 1, state = unk14, the model hidden
// when unk8 is 0; starting in state 1 shows it and runs the links (mode 2). Specter Land's
// Mechanism_SpecterLandLinkRunInit_8014134C is the same plus showing the linked chain.
s32 Mechanism_LinkRunInit_80094930(Mechanism *a) {
    RoomObj *e;

    e = &D_800EC410_game.roomObjs[a->roomObj];
    e->flags = (e->flags & ~ROOMOBJ_MODE_MASK) | ROOMOBJ_MODE_LINKS_ONLY;
    a->unk6 = 0;
    a->state = a->unk14;

    if (a->unk8 == 0 && e->model >= 0) {
        D_800B4E24_roomModels[e->model].areaMask = 0;
    }

    if (a->unk14 == 1) {
        if (e->model >= 0) {
            D_800B4E24_roomModels[e->model].areaMask = 0xFFFF;
        }

        e->flags = (e->flags & ~ROOMOBJ_MODE_MASK) | ROOMOBJ_MODE_RUN;
    }

    return 0;
}

// Mechanism update (bns 082800 and 09C000): in state 1 carries the linked entry along until unk32 reaches steps * 2,
// then stops the links (mode 1) in state 2. Something else (a trigger) puts it in state 1.
s32 Mechanism_LinkRunUpdate_800949F8(Mechanism *a) {
    RoomObj *e;

    e = &D_800EC410_game.roomObjs[a->roomObj];

    if (a->state == LINKRUN_RUN) {
        Mechanism_CarryLinked_80094C4C(a->unkA, (Vec3s *)e, (Vec3s *)&a->unkE);

        if (e->unk32 >= a->unkC * 2) {
            e->flags = (e->flags & ~ROOMOBJ_MODE_MASK) | ROOMOBJ_MODE_LINKS_ONLY;
            a->state = LINKRUN_STOPPED;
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
    obj->flags = (obj->flags & ~ROOMOBJ_MODE_MASK) | ROOMOBJ_MODE_RUN;
    e->state = state;
    // unk12/unk14/unk16 keep the box's x/y/z at the start (StepPlatform_Update_800944C0 keeps the prevPos it passes to Mechanism_CarryLinked in the same three fields)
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

s32 Mechanism_CarryLinked_80094C4C(s16 idx, Vec3s *pos, Vec3s *prevPos) {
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
        if (D_800E55C0_monkeys[i].state == MONKEY_STATE_ACTIVE) {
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
