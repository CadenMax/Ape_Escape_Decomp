#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Arg {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
} Arg;

extern Game D_800EC410_game;
extern s16 D_800EC2F8_playerFloorObj;
extern RoomModel *D_800B4E24_roomModels;

extern s32 Gimmick_MonkeyOnBox_80094F3C(RoomObj *);
extern void Sound_PlaySEAt_80087AF8(s32, RoomObj *);
extern s32 Gimmick_StartMove_80094A9C(s16, s16);
extern s32 Gimmick_CarryLinked_80094C4C(s16, RoomObj *, s16 *);
extern s32 Gimmick_ChainRidden_80094B28(s32);

s32 StepLift_Update_800944C0(Arg *a) {
    RoomObj *e;

    e = &D_800EC410_game.roomObjs[a->unk4];
    switch (a->unk2) {
    case 0:
        if (D_800EC2F8_playerFloorObj == a->unk4 || Gimmick_MonkeyOnBox_80094F3C(e) != 0) {
            if (a->unk6 == 0) {
                e->flags = (e->flags & 0xFFF0) | 2;
                a->unk6 = 1;
                a->unk2 = 1;
                a->unk12 = e->x;
                a->unk14 = e->y;
                a->unk16 = e->z;
                Sound_PlaySEAt_80087AF8(0x9C, e);
                if (a->unkA >= 0) {
                    Gimmick_StartMove_80094A9C(a->unkA, 1);
                }
                break;
            }
        }
        if (D_800EC2F8_playerFloorObj < 0 && a->unk6 != 0) {
            a->unk6 = 0;
        }
        break;
    case 1:
        if (a->unk10 >= 0) {
            Gimmick_CarryLinked_80094C4C(a->unk10, e, &a->unk12);
        }
        if (e->unk32 < a->unkC * 2 + 1) {
            break;
        }
        e->flags = (e->flags & 0xFFF0) | 1;
        a->unk2 = 2;
        Sound_PlaySEAt_80087AF8(0x9C, e);
        a->unk6 = D_800EC2F8_playerFloorObj == a->unk4;
        break;
    case 2:
        if (D_800EC2F8_playerFloorObj == a->unk4 || Gimmick_MonkeyOnBox_80094F3C(e) != 0) {
            if (a->unk6 == 0) {
                e->flags = (e->flags & 0xFFF0) | 2;
                a->unk2 = 3;
                a->unk6 = 1;
                a->unk12 = e->x;
                a->unk14 = e->y;
                a->unk16 = e->z;
                Sound_PlaySEAt_80087AF8(0x9C, e);
                if (a->unkA >= 0) {
                    Gimmick_StartMove_80094A9C(a->unkA, 3);
                }
                break;
            }
        }
        if (D_800EC2F8_playerFloorObj < 0 && a->unk6 != 0) {
            a->unk6 = 0;
        }
        break;
    case 3:
        if (a->unk10 >= 0) {
            Gimmick_CarryLinked_80094C4C(a->unk10, e, &a->unk12);
        }
        if (e->unk32 != 1) {
            break;
        }
        e->flags = (e->flags & 0xFFF0) | 1;
        a->unk2 = 0;
        Sound_PlaySEAt_80087AF8(0x9C, e);
        a->unk6 = D_800EC2F8_playerFloorObj == a->unk4;
        break;
    }
    return 0;
}

s32 func_8009476C(Arg *a) {
    RoomObj *e;
    s32 r;

    e = &D_800EC410_game.roomObjs[a->unk4];
    switch (a->unk2) {
    case 0:
        r = Gimmick_ChainRidden_80094B28(a->unkA);
        if (a->unk6 == 0) {
            if (D_800EC2F8_playerFloorObj == a->unk4 || Gimmick_MonkeyOnBox_80094F3C(e) != 0 || r != 0) {
                e->flags = (e->flags & 0xFFF0) | 2;
                a->unk6 = 1;
                a->unk2 = 1;
                a->unkE = e->x;
                a->unk10 = e->y;
                a->unk12 = e->z;
                Sound_PlaySEAt_80087AF8(0x9C, e);
                break;
            }
        }
        if (D_800EC2F8_playerFloorObj != a->unk4 && r == 0) {
            a->unk6 = 0;
        }
        break;
    case 1:
        Gimmick_CarryLinked_80094C4C(a->unkA, e, &a->unkE);
        if (e->unk32 < a->unkC * 2 + 1) {
            break;
        }
        e->flags = (e->flags & 0xFFF0) | 1;
        a->unk2 = 0;
        Sound_PlaySEAt_80087AF8(0x9C, e);
        if (a->unkA >= 0) {
            r = Gimmick_ChainRidden_80094B28(a->unkA);
        }
        if (D_800EC2F8_playerFloorObj != a->unk4 && r == 0) {
            a->unk6 = 0;
        } else {
            a->unk6 = 1;
        }
        break;
    }
    return 0;
}

s32 func_80094930(Arg *a) {
    RoomObj *e;

    e = &D_800EC410_game.roomObjs[a->unk4];
    e->flags = (e->flags & 0xFFF0) | 1;
    a->unk6 = 0;
    a->unk2 = a->unk14;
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

    e = &D_800EC410_game.roomObjs[a->unk4];
    if (a->unk2 == 1) {
        Gimmick_CarryLinked_80094C4C(a->unkA, e, &a->unkE);
        if (e->unk32 >= a->unkC * 2) {
            e->flags = (e->flags & 0xFFF0) | 1;
            a->unk2 = 2;
        }
    }
    return 0;
}
