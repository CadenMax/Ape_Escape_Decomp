#include "ctx.h"
#include "player.h"
#include "rccar.h"

typedef struct {
    s32 x, y, z;
    u8 pad0C[0x2C - 0xC];
    u32 contact;                        // CollisionShape.contact
} Obj;

typedef struct {
    Obj *obj;
    s16 x;
    s16 y;
    s16 z;
    u8 type;
    u8 rotY;                            // Y rotation, << 6 in the draw (Matrix_RotateY_80014770)
    s16 vx;
    s16 vy;
    s16 vz;
    s16 gy;
    u8 state;
    u8 age;
    u8 count;
    u8 timer;
} Ent;

extern Ent D_800BF060_items[];
extern Player D_800EC2A0_player;
extern RCCar D_800F5AE0_rcCar;
extern u8 D_800B2972_coinRiseTimer;
extern Obj *Collision_AllocShape_80072280(void);
extern void Items_SetCollider_800837B0(Ent *);
extern s32 Collision_Set_80071EA4(s32, Obj *, s32);
extern void Collision_FreeShape_80072334(Obj *);
extern void Collision_Remove_80072078(Obj *);
extern void Effect_SpawnGlow_8006EDD8(void *, s32, s32, s32);
extern void Effect_Spawn_80069918(s32, void *);
extern void Countdown_SetCoin_80098478(void);
extern s32 Ground_GetHeight_80043420(s32, s32, s32);

#define ABSLT(a, b) (((d = (a) - (b)) >= 0) ? (d < 0x200) : ((b) - (a) < 0x200))

void Items_Update_80083D88(void) {
    Ent *e;
    Player *pl;
    RCCar *p2;
    s32 i;
    s32 j;
    s32 near;
    s32 t;
    s32 yy;
    s32 d;

    i = 0x1F;
    e = D_800BF060_items;
    pl = &D_800EC2A0_player;
    p2 = &D_800F5AE0_rcCar;

    for (; i >= 0; i--, e++) {
        if (e->type == 0) {
            continue;
        }

        if (e->state < 2) {
            near = 0;

            if (ABSLT(pl->posX, e->x) && ABSLT(pl->posZ, e->z) && ABSLT(pl->posY, (yy = e->y + 0x80))) {
                near = 1;
            }

            if (p2->active != 0 && !near) {
                if (ABSLT(p2->posX, e->x) && ABSLT(p2->posZ, e->z) && ABSLT(p2->posY, (yy = e->y + 0x80))) {
                    near = 1;
                }
            }

            if (e->obj == 0) {
                if (near) {
                    if ((e->obj = Collision_AllocShape_80072280()) != 0) {
                        Items_SetCollider_800837B0(e);

                        if (Collision_Set_80071EA4(9, e->obj, 0) < 0) {
                            Collision_FreeShape_80072334(e->obj);
                            e->obj = 0;
                        }
                    }
                }
            } else if (!near) {
                Collision_FreeShape_80072334(e->obj);
                Collision_Remove_80072078(e->obj);
                e->obj = 0;
            }
        }

        if (e->obj != 0) {
            switch (e->obj->contact >> 28) {
            case 0:
                break;
            case 1:
            case 2:
            case 3:
            case 4:
            case 8:
            case 11:
            case 12:
            case 13:
                Collision_FreeShape_80072334(e->obj);
                Collision_Remove_80072078(e->obj);
                e->obj = 0;
                t = e->type;
                e->state = 2;
                e->vy = -0x50;
                e->count = 10;
                e->timer = 0;

                if (t == 2 || t == 4) {
                    Effect_SpawnGlow_8006EDD8(&e->x, 4, 0x200, 0);
                    Effect_Spawn_80069918(0x113, &e->x);
                    Effect_Spawn_80069918(0x109, &e->x);

                    for (j = 0; j < 0x14; j++) {
                        Effect_Spawn_80069918(0x25, &e->x);
                    }

                    if (e->type == 4) {
                        D_800B2972_coinRiseTimer = 0x20;
                        e->type = 0;
                        Countdown_SetCoin_80098478();
                    }
                } else {
                    Effect_Spawn_80069918(0x103, &e->x);
                }
                break;
            }
        }

        if (e->type == 0) {
            continue;
        }

        switch (e->state) {
        case 0:
            e->x += e->vx;
            e->y += e->vy;
            e->z += e->vz;
            e->vy += 7;
            e->gy = Ground_GetHeight_80043420(e->x, e->y, e->z) - 0x40;
            if (e->y >= e->gy) {
                if (e->y - e->gy >= 0x81 && (e->vx | e->vz) != 0) {
                    e->x -= e->vx;
                    e->z -= e->vz;
                    e->vx = -e->vx / 2;
                    e->vz = -e->vz / 2;
                } else {
                    e->y = e->gy;
                    e->vy = -e->vy / 3;
                    if (e->vy >= -0xE) {
                        e->state = 1;
                        e->timer = 0xF0;
                    }
                }

                Effect_Spawn_80069918(4, &e->x);
            }

            if (e->age >= 0x5A) {
                e->state = 1;
                e->timer = 0xF0;
            }
            break;
        case 1:
            if (e->timer != 0) {
                if (--e->timer == 0) {
                    e->type = 0;

                    if (e->obj != 0) {
                        Collision_FreeShape_80072334(e->obj);
                        Collision_Remove_80072078(e->obj);
                        e->obj = 0;
                    }
                }
            }
            break;
        case 2:
            e->y += e->vy;
            e->vy += 0xC;

            if (--e->count == 0) {
                e->state = 3;
                e->count = 8;
            }
            break;
        case 3:
            e->rotY += e->count;

            if (--e->count == 0) {
                e->type = 0;
                Effect_Spawn_80069918(0x104, &e->x);
            }
            break;
        }

        if (e->type == 0) {
            continue;
        }

        if (e->state < 2 && e->obj != 0) {
            e->obj->x = e->x;
            e->obj->y = e->y;
            e->obj->z = e->z;
        }

        e->age++;
        e->rotY++;
    }
}
