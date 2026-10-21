#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Arg {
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
} Arg;

extern Game D_800EC410_game;
extern s16 D_800EC2F8_playerFloorObj;
extern RoomModel *D_800B4E24_roomModels;

extern s32 Mechanism_MonkeyOnBox_80094F3C(RoomObj *);
extern void Sound_PlaySEAt_80087AF8(s32, RoomObj *);
extern s32 Mechanism_StartMove_80094A9C(s16, s16);
extern s32 Mechanism_CarryLinked_80094C4C(s16, RoomObj *, s16 *);
extern s32 Mechanism_ChainRidden_80094B28(s32);

// StepLift: unk10 is the carried entry and unk12/14/16 the box's last x/y/z; func_8009476C keeps the last x/y/z in unkE/10/12; func_80094930 starts in state unk14 and hides the model when unk8 is 0
s32 StepPlatform_Update_800944C0(Arg *a) {
    RoomObj *e;

    e = &D_800EC410_game.roomObjs[a->roomObj];

    switch (a->state) {
    case 0:
        if (D_800EC2F8_playerFloorObj == a->roomObj || Mechanism_MonkeyOnBox_80094F3C(e) != 0) {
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

        if (D_800EC2F8_playerFloorObj < 0 && a->riderLatch != 0) {
            a->riderLatch = 0;
        }
        break;
    case 1:
        if (a->unk10 >= 0) {
            Mechanism_CarryLinked_80094C4C(a->unk10, e, &a->unk12);
        }

        if (e->unk32 < a->steps * 2 + 1) {
            break;
        }

        e->flags = (e->flags & 0xFFF0) | 1;
        a->state = 2;
        Sound_PlaySEAt_80087AF8(0x9C, e);
        a->riderLatch = D_800EC2F8_playerFloorObj == a->roomObj;
        break;
    case 2:
        if (D_800EC2F8_playerFloorObj == a->roomObj || Mechanism_MonkeyOnBox_80094F3C(e) != 0) {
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

        if (D_800EC2F8_playerFloorObj < 0 && a->riderLatch != 0) {
            a->riderLatch = 0;
        }
        break;
    case 3:
        if (a->unk10 >= 0) {
            Mechanism_CarryLinked_80094C4C(a->unk10, e, &a->unk12);
        }

        if (e->unk32 != 1) {
            break;
        }

        e->flags = (e->flags & 0xFFF0) | 1;
        a->state = 0;
        Sound_PlaySEAt_80087AF8(0x9C, e);
        a->riderLatch = D_800EC2F8_playerFloorObj == a->roomObj;
        break;
    }

    return 0;
}

s32 func_8009476C(Arg *a) {
    RoomObj *e;
    s32 r;

    e = &D_800EC410_game.roomObjs[a->roomObj];

    switch (a->state) {
    case 0:
        r = Mechanism_ChainRidden_80094B28(a->linked);

        if (a->riderLatch == 0) {
            if (D_800EC2F8_playerFloorObj == a->roomObj || Mechanism_MonkeyOnBox_80094F3C(e) != 0 || r != 0) {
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

        if (D_800EC2F8_playerFloorObj != a->roomObj && r == 0) {
            a->riderLatch = 0;
        }
        break;
    case 1:
        Mechanism_CarryLinked_80094C4C(a->linked, e, &a->unkE);

        if (e->unk32 < a->steps * 2 + 1) {
            break;
        }

        e->flags = (e->flags & 0xFFF0) | 1;
        a->state = 0;
        Sound_PlaySEAt_80087AF8(0x9C, e);

        if (a->linked >= 0) {
            r = Mechanism_ChainRidden_80094B28(a->linked);
        }

        if (D_800EC2F8_playerFloorObj != a->roomObj && r == 0) {
            a->riderLatch = 0;
        } else {
            a->riderLatch = 1;
        }
        break;
    }

    return 0;
}

s32 func_80094930(Arg *a) {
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

s32 func_800949F8(Arg *a) {
    RoomObj *e;

    e = &D_800EC410_game.roomObjs[a->roomObj];

    if (a->state == 1) {
        Mechanism_CarryLinked_80094C4C(a->linked, e, &a->unkE);

        if (e->unk32 >= a->steps * 2) {
            e->flags = (e->flags & 0xFFF0) | 1;
            a->state = 2;
        }
    }

    return 0;
}
