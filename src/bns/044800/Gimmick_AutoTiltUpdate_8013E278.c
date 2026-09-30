#include "ctx.h"
#include "player.h"
#include "game.h"
#include "roomobj.h"

typedef struct Arg0 {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ s16 unk12;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 unk16;
} Arg0;

extern Player D_800EC2A0_player;
extern Game D_800EC410_game;
extern void Sound_PlaySEAt_80087AF8(s32, RoomObj *);
extern s16 TiltPanel_UpdateBox_80092404(Arg0 *, RoomObj *);
extern void RoomModel_RotateByDir_80091CE4(s32, s32, s32);

s32 Gimmick_AutoTiltUpdate_8013E278(Arg0 *e) {
    RoomObj *obj;
    s32 state;

    obj = D_800EC410_game.roomObjs + e->unk4;
    switch (e->unk2) {
    case 0:
        e->unk16 -= e->unk14;
        if (e->unk16 < 0) {
            e->unk16 = 0;
            e->unk2 = 1;
            e->unk6 = 0;
        }
        break;
    case 1:
        e->unk6++;
        if (e->unk12 < e->unk6) {
            e->unk2 = 2;
            if (D_800EC2A0_player.posX >= 0 || D_800EC2A0_player.posZ < -0x7FF) {
                Sound_PlaySEAt_80087AF8(0xB2, obj);
            }
        }
        break;
    case 2:
        e->unk16 += e->unkE;
        if (e->unkA < e->unk16) {
            e->unk16 = e->unkA;
            e->unk2 = 0;
        }
        break;
    }

done:
    obj->shape = TiltPanel_UpdateBox_80092404(e, obj);
    if (e->unkA / 2 < e->unk16) {
        obj->colFlags = 0xE;
    } else {
        obj->colFlags = 6;
    }
    RoomModel_RotateByDir_80091CE4(3, e->unkC, e->unk16);
    return 0;
}
