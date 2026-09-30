#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Anim {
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
} Anim;

extern Game D_800EC410_game;
extern s16 D_800EC2F8_playerFloorObj;
extern s16 D_800AFB04_poweredRideFlag;
extern void EventCam_Start_8004D3BC(s32);
extern void Gimmick_Trigger_8008FD10(s32, Anim *);
extern s16 Sound_PlayLooped_800879B8(s32, s32);
extern void Sound_StopSE_80088144(s32, s32);
extern void Sound_PlaySE_800878D0(s32);
extern void Player_SetMode_8007B3D4(s32);

s32 Gimmick_PoweredRideUpdate_80142908(Anim *arg0) {
    RoomObj *ent;
    SpawnEntry *sub;
    s32 v;

    ent = &D_800EC410_game.roomObjs[arg0->unk4];
    switch (arg0->unk2) {
    case 0:
        sub = &D_800EC410_game.spawnEntries[arg0->unk8];
        v = sub->state;
        if (v == 1) {
            arg0->unk2 = v;
            arg0->unk6 = 0;
            D_800AFB04_poweredRideFlag = v;
            EventCam_Start_8004D3BC(0);
            Gimmick_Trigger_8008FD10(arg0->unkC, arg0);
            arg0->unk16 = Sound_PlayLooped_800879B8(0, 0xC0);
            D_800EC410_game.freezeFlags = 7;
        }
        break;
    case 1:
        arg0->unk6++;
        if (arg0->unkA < arg0->unk6) {
            arg0->unk2 = 3;
            arg0->unk6 = 0;
            Sound_StopSE_80088144(0xC0, arg0->unk16);
        }
        break;
    case 3:
        if (D_800EC2F8_playerFloorObj == arg0->unk4) {
            arg0->unk2 = 4;
            arg0->unk6 = 0;
            ent->flags = (ent->flags & 0xFFF0) | 2;
            Sound_PlaySE_800878D0(0x9C);
            Player_SetMode_8007B3D4(0xB);
            D_800EC410_game.freezeFlags = 0;
        }
        break;
    case 2:
    case 4:
        arg0->unk6++;
        if (arg0->unk6 >= arg0->unkE) {
            ent->flags = (ent->flags & 0xFFF0) | 1;
        }
        break;
    }
    return 0;
}
