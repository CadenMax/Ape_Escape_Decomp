#include "ctx.h"
#include "player.h"
#include "game.h"
#include "rccar.h"

typedef struct Thing {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    u16 unk12;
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
} Thing;

extern Player D_800EC2A0_player;
extern RCCar D_800F5AE0_rcCar;
extern Game D_800EC410_game;
extern void func_8013FC18(s16, s16);
extern void Camera_MoveCurrent_800476B0(s16, s16, s16);
extern s32 Ground_GetHeight_80043420(s32, s32, s32);
extern void Player_SetState_80064268(s32);

// // D_800B3404_roomObjHandlers[9], the kind-9 area box: while Spike (or the RC car) is inside, moves him by (unk2A, unk2C, unk2E) * unk1C per frame; sub-kind 0x300 adds to his move vector (halved in stateFlags class 0x80), 0x800 calls the stage module's func_8013FC18, 0x100 only in class 0xC0.
s32 RoomObjKind09_AreaPush_8008A590(Thing *a) {
    Player *p;
    RCCar *q;
    s16 dx, dy, dz;
    s16 kind;
    s16 off;

    dz = 0;
    dy = 0;
    dx = 0;
    kind = a->unk12 & 0xF00;
    if (a->unk2A != 0) {
        dx = a->unk2A * a->unk1C;
    }
    if (a->unk2C != 0) {
        dy = a->unk2C * a->unk1C;
    }
    if (a->unk2E != 0) {
        dz = a->unk2E * a->unk1C;
    }
    off = 0;
    if (kind == 0x300 && (D_800EC2A0_player.stateFlags & 0xF0) == 0x60) {
        off = D_800EC2A0_player.height;
    }
    p = &D_800EC2A0_player;
    if (p->posX < a->unk0 - a->unk6 || a->unk0 + a->unk6 < p->posX ||
        p->posZ < a->unk4 - a->unkA || a->unk4 + a->unkA < p->posZ ||
        p->posY + off < a->unk2 - a->unk8 || a->unk2 < p->posY + off) {
        goto next;
    }
    switch (kind) {
    case 0x800:
        func_8013FC18(dx, dz);
        break;
    case 0x300:
        if (D_800EC410_game.room == 0x1D) {
            func_8013FC18(dx, dz);
        }
        if ((p->stateFlags & 0xF0) == 0x80) {
            p->moveX += dx / 2;
            p->moveY += dy / 2;
            p->moveZ += dz / 2;
        } else {
            p->moveX += dx;
            p->moveY += dy;
            p->moveZ += dz;
        }
        Camera_MoveCurrent_800476B0(dx, 0, dz);
        p = &D_800EC2A0_player;
        if ((p->stateFlags & 0xF0) == 0x60) {
            if (Ground_GetHeight_80043420(p->posX + p->moveX, p->posY + p->moveY, p->posZ + p->moveZ) > p->posY + p->moveY) {
                Player_SetState_80064268(8);
            }
        }
        break;
    case 0x100:
        if ((p->stateFlags & 0xF0) != 0xC0) {
            break;
        }
    default:
        D_800EC2A0_player.posX += dx;
        D_800EC2A0_player.posY += dy;
        D_800EC2A0_player.posZ += dz;
        Camera_MoveCurrent_800476B0(dx, dy, dz);
        break;
    }
next:
    q = &D_800F5AE0_rcCar;
    if (q->active == 0) {
        return 0;
    }
    if (q->posX < a->unk0 - a->unk6 || a->unk0 + a->unk6 < q->posX ||
        q->posZ < a->unk4 - a->unkA || a->unk4 + a->unkA < q->posZ ||
        q->posY < a->unk2 - a->unk8 || a->unk2 < q->posY) {
        return 0;
    }
    if (kind != 0x300 && kind != 0x800) {
        q->posX += dx;
        q->posY += dy;
        q->posZ += dz;
    }
    return 0;
}
