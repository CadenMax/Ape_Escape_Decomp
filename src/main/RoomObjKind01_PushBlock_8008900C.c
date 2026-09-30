#include "ctx.h"
#include "player.h"
#include "roommodel.h"

typedef struct Vec3s16 {
    s16 x;
    s16 y;
    s16 z;
} Vec3s16;

typedef struct Struct8008900C {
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
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    s16 unk26;
    s16 unk28;
    s16 unk2A;
    s16 unk2C;
    s16 unk2E;
    s16 unk30;
    s16 unk32;
    s16 unk34;
    s16 unk36;
} Struct8008900C;

extern RoomModel *D_800B4E24_roomModels;
extern s32 D_800B3448_pushBlockSeTimer;
extern Player D_800EC2A0_player;
extern struct StructEC410 {
    s8 pad0[0x812E];
    u16 unk812E;
} D_800EC410_game;

extern void Sound_PlaySE_800878D0(s32);
extern void RoomObj_MoveRiders_8008AB4C(Struct8008900C *, Vec3s16 *, s16);
extern s16 RoomObj_AreaMask_80088ACC(Struct8008900C *);
extern s32 RoomObj_ProbeGround_8008B484(Struct8008900C *, s16, s16, s16 *);

// // D_800B3404_roomObjHandlers[1], the kind-1 push block: falls with gravity (+0x10 per frame) to RoomObj_ProbeGround; while player stateFlags & 0xF0 == 0x70 and unk32 (the pusher) >= 0 it moves by the player's moveX/moveZ instead, halving the step until clear, with SE 0xAE / 0xB1 by Game.unk812E every 0x18 frames.
s32 RoomObjKind01_PushBlock_8008900C(Struct8008900C *obj, s16 id) {
    Vec3s16 move;
    s16 groundY;
    s16 aheadY;
    s16 dx;
    s16 dz;
    s16 t;

    move.z = 0;
    move.y = 0;
    move.x = 0;

    if (obj->unk2 >= 0xC01) {
        if (obj->unkE >= 0) {
            D_800B4E24_roomModels[obj->unkE].areaMask = 0;
        }
        obj->unk18 = (obj->unk18 & 0x8000) | 1;
        return 0;
    }

    if (D_800B3448_pushBlockSeTimer > 0) {
        D_800B3448_pushBlockSeTimer--;
    }

    if (obj->unk32 < 0 || (D_800EC2A0_player.stateFlags & 0xF0) != 0x70) {
        RoomObj_ProbeGround_8008B484(obj, 0, 0, &groundY);
        if ((obj->unk34 != 0 || obj->unk36 != 0) &&
            (RoomObj_ProbeGround_8008B484(obj, obj->unk34, obj->unk36, &aheadY), groundY < aheadY)) {
            move.x = obj->unk34;
            groundY = aheadY;
            move.z = obj->unk36;
        } else {
            move.z = 0;
            move.x = 0;
        }
        t = obj->unk1C + 0x10;
        obj->unk1C = t;
        move.y = t;
        if (obj->unk2 + t > groundY) {
            move.y = groundY - obj->unk2;
            if (move.y == 0) {
                move.z = 0;
                move.x = 0;
            }
            obj->unk1C = 0;
        }
    } else {
        move.x = D_800EC2A0_player.moveX;
        move.z = D_800EC2A0_player.moveZ;
        while (RoomObj_ProbeGround_8008B484(obj, move.x, move.z, &groundY) != 0) {
            dx = move.x / 2;
            dz = move.z / 2;
            if (dx == 0 && dz == 0) {
                move.z = 0;
                move.x = 0;
                break;
            }
            move.x -= dx;
            move.z -= dz;
        }
        obj->unk1C = 0x20;
        move.y = 0x20;
        if (groundY < obj->unk2 + 0x20) {
            move.y = groundY - obj->unk2;
            obj->unk1C = 0;
        }
        if (D_800B3448_pushBlockSeTimer == 0) {
            D_800B3448_pushBlockSeTimer = 0x18;
            if (D_800EC410_game.unk812E == 0xB) {
                Sound_PlaySE_800878D0(0xAE);
            } else if (D_800EC410_game.unk812E == 0xF || D_800EC410_game.unk812E == 0x65) {
                Sound_PlaySE_800878D0(0xB1);
            }
        }
    }

    if (obj->unkE >= 0) {
        D_800B4E24_roomModels[obj->unkE].posX += move.x;
        D_800B4E24_roomModels[obj->unkE].posY += move.y;
        D_800B4E24_roomModels[obj->unkE].posZ += move.z;
    }
    RoomObj_MoveRiders_8008AB4C(obj, &move, id);
    obj->unk0 += move.x;
    obj->unk2 += move.y;
    obj->unk4 += move.z;
    obj->unk34 = move.x;
    obj->unk36 = move.z;
    obj->unk20 = RoomObj_AreaMask_80088ACC(obj);
    return 0;
}
