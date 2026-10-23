// bouncer.c: three mechanisms that push the player (the push box that carries Spike through its box, the
// bouncer that throws him up or aside, the reflecting wall that turns him back) and a box test with
// margins, 0x80093820-0x800944BC, PushBox_Init .. RoomObj_ContainsPointMargin in address order. One of the
// developers' original files, recovered from the link layout: nop padding closes the text on both sides (1
// word after HazardSphere_Update, 1 before StepPlatform_Update at 0x800944C0); its rodata (the jump table
// jtbl_800A6840) starts on a 16-byte boundary (build/tu-map/main.tsv). The file name is ours, from
// Bouncer_Init; no string names it.
#include "ctx.h"
#include "player.h"
#include "game.h"
#include "roomobj.h"
#include "roommodel.h"

#define ABS(x) (((x) < 0) ? -(x) : (x))

// A Mechanism (include/roomobj.h) as the push box reads it.
typedef struct PushBoxMech {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state: 0 waiting, 1 pushed
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 timer;                          // set to 0x1E at a push; state 1 counts it below 0 (31 frames) before it can push again
    s16 axis;                           // push axis: 1 = z, else x (Mechanism_PushDirInBox)
} PushBoxMech;

// A position as three s32 (the player's posX/posY/posZ).
typedef struct Pos {
    s32 x;
    s32 y;
    s32 z;
} Pos;

extern Player D_800EC2A0_player;
extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

s32 Mechanism_PushDirInBox_80093928(s16 axis, RoomObj *box, SVECTOR *dir);
s32 RoomObj_ContainsPointMargin_80094410(RoomObj *b, Pos *p, s16 mx, s16 mz);
extern s32 rsin(s32);
extern void VectorNormalSS(SVECTOR *, SVECTOR *);
extern void Player_SetPush_80066F4C(SVECTOR *, s32);
extern s32 RoomObj_ContainsPoint_800909FC(RoomObj *, s32, s32, s32);
extern void Pad_Vibrate_8001418C(s32, s32, s32);
extern void Sound_PlaySE_800878D0(s32);
extern void Player_SetBounce_80066F94(void);
extern void Matrix_FromScale_800147F0(SVECTOR *, s32);
extern s32 Collision_DiagonalDistance_80077518(s32, s32 *, RoomObj *, void *);

// ---- Push box ------------------------------------------------------------

// Was Bumper_Init. In game (in-game check 2026-10-08) the paired update (func_80093868 below) carries Spike
// along through its box at about twice walking speed with the stick released (in the stub run he stops), so
// the object pushes, it does not bounce him back.
s32 PushBox_Init_80093820(PushBoxMech *o) {
    RoomObj *e;

    e = &D_800EC410_game.roomObjs[o->roomObj];
    e->flags |= 0x8000;
    o->state = 0;
    o->timer = 0;
    return 0;
}

s32 func_80093868(PushBoxMech *o) {
    RoomObj *e;
    SVECTOR v;

    e = &D_800EC410_game.roomObjs[o->roomObj];

    switch (o->state) {
    case 0:
        if (Mechanism_PushDirInBox_80093928(o->axis, e, &v) != 0) {
            o->state = 1;
            o->timer = 0x1E;
            Player_SetPush_80066F4C(&v, 0x1E);
        }
        break;
    case 1:
        if (--o->timer < 0) {
            o->state = 0;
        }
        break;
    }

    return 0;
}

s32 Mechanism_PushDirInBox_80093928(s16 axis, RoomObj *box, SVECTOR *dir) {
    Player *p = &D_800EC2A0_player;

    if (RoomObj_ContainsPoint_800909FC(box, p->posX, p->posY, p->posZ) == 0) {
        return 0;
    }

    if (axis == 1) {
        dir->vy = 0;
        dir->vx = 0;
        dir->vz = (box->z < p->posZ) ? -0x1000 : 0x1000;
    } else {
        dir->vy = 0;
        dir->vz = 0;
        dir->vx = (box->x < p->posX) ? -0x1000 : 0x1000;
    }

    return 1;
}

// ---- Bouncer -------------------------------------------------------------

// Was Trampoline_Init. In game (room 0x07, in-game check 2026-10-08) the object is a red shelf-shaped mushroom
// on a tree trunk; landing on it throws Spike up (y -512 -> -1567) and he bounces again on the next landing.
s32 Bouncer_Init_800939FC(Mechanism *e) {
    RoomObj *obj;

    obj = &D_800EC410_game.roomObjs[e->roomObj];
    e->state = 0;
    e->unk6 = 0;
    // unkC > 0: the bouncer plays the model's animation (state 3 in Bouncer_Update) instead of squashing the model
    if (e->unkC > 0) {
        *D_800B4E24_roomModels[obj->model].model |= 0x2000;
    }

    return 0;
}

s32 Bouncer_Update_80093A6C(Mechanism *e) {
    SVECTOR v;
    SVECTOR push;
    RoomObj *obj;
    Player *c;
    Player *c2;
    s32 dx;
    s32 dz;
    s32 r;
    s32 y;
    u16 room;

    obj = &D_800EC410_game.roomObjs[e->roomObj];
    // unk8 is the squash amount (0x300, halved after each wobble), unkA the wobble phase (+0x100 per frame) or animation frame; unk12 > 0 turns the side push off; state 3 steps the frame by unkE up to unk10 frames
    switch (e->state) {
    case 0:
        c = &D_800EC2A0_player;
        if (c->floorObj == e->roomObj) {
            if (e->unkC > 0) {
                e->state = 3;
            } else {
                e->state = 1;
            }

            e->unk8 = 0x300;
            e->unkA = 0;
            Pad_Vibrate_8001418C(0, 1, 5);
            room = D_800EC410_game.room;
            if (room == 7) {
                Sound_PlaySE_800878D0(0xB5);
            } else if (room == 0x51 || room == 0x52 || room == 0x54) {
                Sound_PlaySE_800878D0(0xB3);
            } else if (room == 0x32) {
                Sound_PlaySE_800878D0(0xB6);
            } else if (room == 0x47) {
                Sound_PlaySE_800878D0(0xAE);
            }

            Player_SetBounce_80066F94();
            break;
        }

        if (e->unk12 > 0) {
            break;
        }

        dx = obj->x - c->posX;
        dz = obj->z - c->posZ;
        r = obj->sizeX + c->radius + 0x20;
        if (dx * dx + dz * dz > r * r) {
            break;
        }

        y = obj->y;
        if (y < c->posY) {
            break;
        }

        if (c->posY < y - obj->sizeY) {
            break;
        }

        if (e->unkC > 0) {
            e->state = 3;
        } else {
            e->state = 2;
        }

        if (D_800EC410_game.room == 0x19) {
            Sound_PlaySE_800878D0(0xBB);
        }

        e->unk8 = 0x300;
        e->unkA = 0;
        Pad_Vibrate_8001418C(0, 1, 5);
        c2 = &D_800EC2A0_player;
        v.vx = c2->posX + c2->moveX - obj->x;
        v.vy = 0;
        v.vz = c2->posZ + c2->moveZ - obj->z;
        VectorNormalSS(&v, &v);
        push.vx = c2->moveX;
        push.vy = 0;
        push.vz = c2->moveZ;
        VectorNormalSS(&push, &push);
        push.vx += v.vx;
        push.vy = 0;
        push.vz += v.vz;
        VectorNormalSS(&push, &push);
        c2->dir.vx = push.vx;
        c2->dir.vz = push.vz;
        Player_SetPush_80066F4C(&push, 0x1E);
        break;
    case 1:
        v.vx = 0x1000;
        v.vy = 0x1000;
        v.vz = 0x1000;

        if (e->unk8 < 0x80) {
            e->state = 0;
        } else {
            v.vy = 0x1000 - e->unk8 * rsin(e->unkA) / 4096;
            e->unkA += 0x100;
            if (e->unkA > 0x1000) {
                e->unkA = 0;
                e->unk8 /= 2;
            }
        }

        if ((*D_800B4E24_roomModels[obj->model].model & 0xF) == 3) {
            Matrix_FromScale_800147F0(&v, D_800B4E24_roomModels[obj->model].rotOrMtx);
        }
        break;
    case 2:
        v.vx = 0x1000;
        v.vy = 0x1000;
        v.vz = 0x1000;

        if (e->unk8 < 0x80) {
            e->state = 0;
        } else {
            v.vx = 0x1000 - e->unk8 * rsin(e->unkA) / 4096;
            v.vz = 0x1000 - e->unk8 * rsin(e->unkA) / 4096;
            e->unkA += 0x100;
            if (e->unkA > 0x1000) {
                e->unkA = 0;
                e->unk8 /= 2;
            }
        }

        if ((*D_800B4E24_roomModels[obj->model].model & 0xF) == 3) {
            Matrix_FromScale_800147F0(&v, D_800B4E24_roomModels[obj->model].rotOrMtx);
        }
        break;
    case 3:
        e->unkA += e->unkE;
        if (e->unkA >= e->unk10 << 12) {
            e->unkA = 0;
            e->state = 0;
        }

        D_800B4E24_roomModels[obj->model].frame = e->unkA;
        break;
    }

    return 0;
}

// ---- Reflect wall --------------------------------------------------------

s32 ReflectWall_Init_80093F54(Mechanism *e) {
    RoomObj *item;

    item = &D_800EC410_game.roomObjs[e->roomObj];

    if (e->unk8 >= 4) {
        item->flags |= 0x8000;
    }

    if (item->model >= 0) {
        *D_800B4E24_roomModels[item->model].model |= 0x2000;
    }

    e->state = 0;
    e->unk6 = 0;
    return 0;
}

s32 ReflectWall_Update_80093FE4(Mechanism *ent) {
    SVECTOR push;
    u8 foot[16];
    RoomObj *item;
    s32 d;
    s32 *p;
    s32 e;

    item = &D_800EC410_game.roomObjs[ent->roomObj];
    // unkC/unkE are the x/z margins around the box (unkC also the largest diagonal distance), unkA the push frames and animation length, unk6 the animation counter, unk10 + 1 the model's frame count
    switch (ent->state) {
    case 0:
        if (RoomObj_ContainsPointMargin_80094410(item, (Pos *)&D_800EC2A0_player.posX, ent->unkC, ent->unkE) == 0) {
            return 0;
        }

        switch (ent->unk8) {
        case 0:
        case 2:
            if (D_800EC2A0_player.moveX == 0 || D_800EC2A0_player.moveZ == 0) {
                D_800EC2A0_player.moveX = D_800EC2A0_player.moveZ = 1;
            }

            push.vy = 0;
            push.vx = -D_800EC2A0_player.moveX;
            push.vz = D_800EC2A0_player.moveZ;
            break;
        case 1:
        case 3:
            if (D_800EC2A0_player.moveX == 0 || D_800EC2A0_player.moveZ == 0) {
                D_800EC2A0_player.moveX = D_800EC2A0_player.moveZ = 1;
            }

            push.vy = 0;
            push.vx = D_800EC2A0_player.moveX;
            push.vz = -D_800EC2A0_player.moveZ;
            break;
        case 4:
        case 6:
            d = Collision_DiagonalDistance_80077518(0, &D_800EC2A0_player.posX, item, foot);
            if (D_800EC410_game.room == 0x54 && ent->unkC < d) {
                return 0;
            }

            if (ABS(d) > ent->unkC) {
                return 0;
            }

            if (D_800EC2A0_player.moveX == 0 || D_800EC2A0_player.moveZ == 0) {
                D_800EC2A0_player.moveX = D_800EC2A0_player.moveZ = 1;
            }

            push.vy = 0;
            push.vx = -D_800EC2A0_player.moveZ;
            push.vz = -D_800EC2A0_player.moveX;
            break;
        case 5:
        case 7:
            p = &D_800EC2A0_player.posX;
            e = Collision_DiagonalDistance_80077518(0xC00, p, item, foot);
            if (ABS(e) > ent->unkC) {
                return 0;
            }

            if (D_800EC2A0_player.moveX == 0 || D_800EC2A0_player.moveZ == 0) {
                D_800EC2A0_player.moveX = D_800EC2A0_player.moveZ = 1;
            }

            push.vx = D_800EC2A0_player.moveZ;
            push.vz = D_800EC2A0_player.moveX;
            push.vy = 0;
            break;
        }

        D_800EC2A0_player.moveX = push.vx * 5;
        D_800EC2A0_player.moveZ = push.vz * 5;
        VectorNormalSS(&push, &push);
        D_800EC2A0_player.dir.vx = push.vx;
        D_800EC2A0_player.dir.vz = push.vz;
        ent->state = 1;

        if (D_800EC410_game.room == 0x15) {
            Sound_PlaySE_800878D0(0xB3);
        } else if (D_800EC410_game.room == 0x54) {
            Sound_PlaySE_800878D0(0xB4);
        }

        Player_SetPush_80066F4C(&push, ent->unkA);
        return 0;
    case 1:
        ent->unk6 += 2;
        if (ent->unk6 >= ent->unkA) {
            ent->state = 2;
            ent->unk6 = ent->unkA - 1;
        }
        break;
    case 2:
        ent->unk6 -= 2;
        if (ent->unk6 < 0) {
            ent->state = 0;
            ent->unk6 = 0;
        }
        break;
    default:
        return 0;
    }

    if (item->model >= 0) {
        D_800B4E24_roomModels[item->model].frame = ent->unk6 * ((ent->unk10 + 1) << 12) / ent->unkA;
    }

    return 0;
}

s32 RoomObj_ContainsPointMargin_80094410(RoomObj *b, Pos *p, s16 mx, s16 mz) {
    if (b->x + b->sizeX + mx >= p->x && p->x >= b->x - b->sizeX - mx && b->z + b->sizeZ + mz >= p->z &&
        p->z >= b->z - b->sizeZ - mz && p->y >= b->y - b->sizeY && b->y >= p->y) {
        return 1;
    }

    return 0;
}
