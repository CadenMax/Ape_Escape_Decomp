// switch.c: triggering mechanisms (Mechanism_Trigger, the per-type reaction when one entry triggers
// another, and enabling a chain of entries) and the triggers themselves (the touch and floor switches, the
// box-occupied and point-in-box tests, the touch turner, the caught-count trigger, swapping a room model's
// mesh), 0x8008FD10-0x80090F84, Mechanism_Trigger .. Mechanism_SwapModel in address order. One of the
// developers' original files, recovered from the link layout: nop padding closes the text on both sides (2
// words after SlideDoor_Move, 3 before Mechanism_EmptyInit at 0x80090F90); its rodata (Mechanism_Trigger's
// jump table jtbl_800A6650) starts on a 16-byte boundary after 8 bytes of padding (build/tu-map/main.tsv).
// The map rates this row "medium": four 16-aligned function starts inside it (TouchSwitch_Init among them,
// where the name family changes) have no data on either side to rule a hidden boundary in or out. The file
// name is ours, from TouchSwitch / FloorSwitch; no string names it.
#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"
#include "player.h"
#include "monkey.h"
#include "rccar.h"

// A Mechanism (include/roomobj.h) as the touch turner reads it.
typedef struct TouchTurnerMech {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 turnMax;                        // cap of count (box sizeY * 2)
    s16 unk8[5];                        // 0x08 [1..4]: the models it turns
    s16 unk12;                          // 0x12
    s16 rate;                           // turn added to count each frame
    s16 turn;                           // 0x16 Mechanism.unk16 slot (other entries read it as count); here the accumulated turn, capped at turnMax
} TouchTurnerMech;

// A Mechanism (include/roomobj.h) as the caught-count trigger reads it.
typedef struct CaughtTriggerMech {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 fired;                          // 1 once unkC has been triggered
    s16 countMode;                      // 0 = the room's caught count (Lamp_RoomCaughtCheck), else Stage_CountCaughtMonkeys
    s16 threshold;                      // count that fires the trigger (< 0: fires when Lamp_RoomCaughtCheck reports all of the room's monkeys caught)
    s16 target;                         // spawn entry triggered
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 count;                          // 0x16 Mechanism.unk16: the caught count
} CaughtTriggerMech;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;
extern Player D_800EC2A0_player;
extern RCCar D_800F5AE0_rcCar;
extern Monkey D_800E55C0_monkeys[8];

s32 Mechanism_EnableChain_80090310(Mechanism *e);
s32 Mechanism_BoxOccupied_80090834(s32 checkMonkeys, RoomObj *obj);
int RoomObj_ContainsPoint_800909FC(RoomObj *bounds, int x, int y, int z);
s32 CaughtTrigger_Update_80090E74(CaughtTriggerMech *trig);
s32 Mechanism_SwapModel_80090F34(s16 model, s16 mesh, s16 arg2, s16 arg3);
extern void SwingDoor_RotateBox_8008EDDC(RoomObj *, s16, s32);
extern void Sound_PlaySEAt_80087AF8(s32, RoomObj *);
extern void Sound_PlaySE_800878D0(s32);
extern void func_801414A0(Mechanism *);
extern void RoomModel_BindFromTable_80015CE8(void *arg0, s32 arg1);
extern void RotMatrixZYX(SVECTOR *, MATRIX *);
extern s32 Monkey_RoomCaughtCheck_80097534(s32 *);
extern s32 Stage_CountCaughtMonkeys_800975E4(void);

// ---- Triggering ----------------------------------------------------------

s32 Mechanism_Trigger_8008FD10(s16 idx, Mechanism *other) {
    Mechanism *s;
    RoomObj *e;
    s32 x;
    s32 y;

    if (idx < 0) {
        return 0;
    }

    s = &D_800EC410_game.mechanisms[idx];
    e = &D_800EC410_game.roomObjs[s->roomObj];

    switch (s->type) {
    case 101:
        switch (s->state) {
        case 4:
            if (((u16)s->unk8) < 8) {
                s->state = 5;
                e->flags |= 0x8000;
                break;
            }

            if (other->state == 0) {
                s->state = 5;
            }
            break;
        case 5:
            if (((u16)s->unk8) < 8) {
                e->flags |= 0x8000;
                s->state = 2;
                SwingDoor_RotateBox_8008EDDC(e, s->unk8, 2);
                break;
            }

            if (other->state == 1) {
                s->state = 2;
            }
            break;
        case 2:
            if (((u16)s->unk8) < 8) {
                e->flags |= 0x8000;
                s->state = 5;
                SwingDoor_RotateBox_8008EDDC(e, s->unk8, 5);
                break;
            }

            if (other->state == 0) {
                s->state = 5;
            }
            break;
        case 1:
            if (((u16)s->unk8) < 8) {
                e->flags |= 0x8000;
                s->state = 2;
                break;
            }

            if (other->state == 1) {
                if (e->model >= 0) {
                    D_800B4E24_roomModels[e->model].areaMask = 0xFFFF;
                }

                s->state = 2;
            }
            break;
        }
        break;
    // type 2 sub-types 0x2E-0x31 (unk8): toggles state 0 <-> 2 with SE 0x75; binds mesh unk12 on entering state 2, unkE on entering state 0
    case 2:
        // both branches share the model-swap call at the end of the switch; calling it here
        // instead duplicates the code, so the gotos are needed for the byte match
        if ((u32)(((u16)s->unk8) - 0x2E) < 4) {
            Sound_PlaySEAt_80087AF8(0x75, e);

            if (s->state == 2) {
                y = 0;
                x = s->unkE;
                s->state = 0;
                goto call;
            } else if (s->state == 0) {
                x = s->unk12;
                y = 0;
                s->state = 2;
                goto call;
            }
        }
        break;
    case 38:
    case 39:
        if (s->state == 4) {
            s->state = 5;
            e->flags |= 0x8000;
        }
        break;
    case 3:
    case 20:
        if (s->state == 0) {
            s->state = 1;
        } else if (s->state == 2) {
            s->state = 3;
        } else {
            break;
        }

        e->flags |= 0x8000;
        break;
    case 22:
        if (D_800EC410_game.stage == 6 || D_800EC410_game.room == 0x65) {
            Sound_PlaySEAt_80087AF8(0xB0, e);
        }
    case 6:
        s->state = 1;

        if (e->model >= 0) {
            D_800B4E24_roomModels[e->model].areaMask = 0xFFFF;
        }

        e->flags = (e->flags & 0xFFF0) | 2;
        break;
    case 10:
        Mechanism_EnableChain_80090310(s);
        break;
    // type 5: unkA becomes the room object's colFlags; kind bits 8-11 become 4 if unkA & 0xE, else 5; then triggers unkC and sets state 2
    case 5:
        e->colFlags = s->unkA;
        e->kind &= 0xF0FF;

        if (s->unkA & 0xE) {
            e->kind |= 0x400;
        } else {
            e->kind |= 0x500;
        }

        Mechanism_Trigger_8008FD10(s->unkC, s);
        s->state = 2;

        if (D_800EC410_game.room == 0x10) {
            Sound_PlaySE_800878D0(0xB0);
        }
        break;
    // type 25: unkE/unk10/unk12 keep the room object's x/y/z at the trigger
    case 25:
        s->state = 1;
        s->unkE = e->x;
        s->unk10 = e->y;
        s->unk12 = e->z;
        e->flags = (e->flags & 0xFFF0) | 2;
        break;
    case 44:
        s->state = 2;
        e->flags = (e->flags & 0xFFF0) | 2;
        break;
    case 26:
    case 29:
        if (other->state == 0) {
            s->state = 1;
        } else {
            s->state = 2;
        }

        if (D_800EC410_game.room == 0x15) {
            Sound_PlaySEAt_80087AF8(0x9B, e);
        }
        break;
    case 36:
        if (other->state == 0 && s->state == 0) {
            s->state = 1;
        }

        s = &D_800EC410_game.mechanisms[idx + 1];
        if (other->state == 0 && s->state == 0) {
            s->state = 1;
        }
        break;
    case 31:
        if (other->state == 0 && s->state == 0) {
            s->state = 1;
        }
        break;
    case 40:
        if (other->state == 0 && s->state == 0) {
            s->state = 1;
            e->flags = (e->flags & 0xFFF0) | 2;
        }
        break;
    case 7:
        s->state = 1;
        break;
    case 27:
        if ((other->state == 0 && other->type == 2) || other->type == 0x1B) {
            Mechanism_Trigger_8008FD10(s->unkC, s);
            s->state = 1;
        }
        break;
    // type 28: mesh unk10 while the triggering entry's state is 0, else mesh unkE
    case 28:
        y = 0;

        if (other->state == 0) {
            x = s->unk10;
        } else {
            x = s->unkE;
        }

    call:
        // called with full-width arguments (no s16 truncation of x / y), as through a declaration with s32 parameters
        ((s32 (*)(s32, s32, s32, s32))Mechanism_SwapModel_80090F34)(e->model, x, x, y);
        break;
    // type 30: unk8 and unkA are two entry indices, both set to state 5
    case 30:
        { Mechanism *t = &D_800EC410_game.mechanisms[(s16)s->unk8]; t->state = 5; }
        { Mechanism *t = &D_800EC410_game.mechanisms[(s16)s->unkA]; t->state = 5; }
        break;
    case 41:
        if (s->state == 0) {
            func_801414A0(s);
        }
        break;
    }

    return 0;
}

s32 Mechanism_EnableChain_80090310(Mechanism *e) {
    RoomObj *obj;
    s16 idx;

    idx = e->roomObj;
    if (idx < 0) {
        return 0;
    }

    obj = &D_800EC410_game.roomObjs[idx];
    e->state = 1;

    if (obj->model >= 0) {
        D_800B4E24_roomModels[obj->model].areaMask = 0xFFFF;
    }

    obj->flags = (obj->flags & 0xFFF0) | 2;

    if (e->unkE >= 0) {
        Mechanism_EnableChain_80090310(&D_800EC410_game.mechanisms[e->unkE]);
    }

    if (e->unk10 >= 0) {
        Mechanism_EnableChain_80090310(&D_800EC410_game.mechanisms[e->unk10]);
    }

    if (e->unk12 >= 0) {
        Mechanism_EnableChain_80090310(&D_800EC410_game.mechanisms[e->unk12]);
    }

    // unkE/unk10/unk12 were the chained entries; once enabled they keep the box's x/y/z
    e->unkE = obj->x;
    e->unk10 = obj->y;
    e->unk12 = obj->z;
    return 0;
}

// ---- Switches and triggers -----------------------------------------------

s32 TouchSwitch_Init_80090450(Mechanism *e) {
    s32 initState;
    s16 model;
    s32 cur;
    u16 id;
    RoomObj *obj;

    obj = &D_800EC410_game.roomObjs[e->roomObj];
    id = e->unk8;
    // sub-types 0x2A-0x2D (unk8): unkA != 0 starts it hit (triggers unkC); meshes unkE unhit / unk10 hit. Sub-types 0x2E-0x31: unkA is the start state 0/1/2, meshes unkE/unk10/unk12
    if ((u32) (id - 0x2A) < 4U) {
        if (e->unkA == 0) {
            cur = e->unkE;
            e->state = 0;
        } else {
            cur = e->unk10;
            Mechanism_Trigger_8008FD10(e->unkC, e);
            e->state = 1;
            obj->flags |= 0x8000;
        }

        Mechanism_SwapModel_80090F34(obj->model, cur, e->unkE, e->unk10);
    } else if ((u16) (id - 0x2E) < 4U) {
        initState = e->unkA;
        if (initState == 0) {
            cur = e->unkE;
            e->state = 0;
        } else if (initState == 1) {
            cur = e->unk10;
            Mechanism_Trigger_8008FD10(e->unkC, e);
            e->state = initState;
            obj->flags |= 0x8000;
        } else {
            cur = e->unk12;
            e->state = 2;
        }

        if (e->unkE >= 0 && e->unk10 >= 0 && e->unk12 >= 0) {
            model = obj->model;
            if (model >= 0) {
                RoomModel_BindFromTable_80015CE8(&D_800B4E24_roomModels[model], cur);
            }
        }
    }

    return 0;
}

s32 TouchSwitch_Update_800905E0(Mechanism *e) {
    RoomObj *obj;
    s16 val;

    obj = &D_800EC410_game.roomObjs[e->roomObj];
    // the first touch triggers entry unkC and shows mesh unk10
    if (e->state == 0 && obj->contact >= 0) {
        Mechanism_Trigger_8008FD10(e->unkC, e);
        e->state = 1;
        obj->flags |= 0x8000;
        val = e->unk10;
        Mechanism_SwapModel_80090F34(obj->model, val, val, 0);
    }

    return 0;
}

s32 FloorSwitch_Init_80090684(Mechanism *e) {
    RoomObj *obj;
    s16 val;

    obj = &D_800EC410_game.roomObjs[e->roomObj];
    // unkA != 0 starts it pressed (triggers unkC at once); unkE is the up mesh, unk10 the pressed mesh
    if (e->unkA == 0) {
        e->state = 0;
        obj->flags |= 0x8000;
        val = e->unkE;
        Mechanism_SwapModel_80090F34(obj->model, val, val, e->unk10);
    } else {
        Mechanism_Trigger_8008FD10(e->unkC, e);
        e->state = 1;
        obj->flags |= 0x8000;
        val = e->unk10;
        Mechanism_SwapModel_80090F34(obj->model, val, e->unkE, val);
    }

    return 0;
}

s32 FloorSwitch_Update_80090740(Mechanism *e) {
    RoomObj *obj;

    obj = &D_800EC410_game.roomObjs[e->roomObj];
    // state 0 up, 1 pressed; unkC is triggered on press and again on release, unk10/unkE are the pressed/up meshes
    switch (e->state) {
    case 0:
        if (Mechanism_BoxOccupied_80090834(1, obj) != 0) {
            Mechanism_Trigger_8008FD10(e->unkC, e);
            e->state = 1;
            Sound_PlaySEAt_80087AF8(0x75, obj);
            Mechanism_SwapModel_80090F34(obj->model, e->unk10, e->unkE, e->unk10);
        }
        break;
    case 1:
        if (Mechanism_BoxOccupied_80090834(1, obj) == 0) {
            Mechanism_Trigger_8008FD10(e->unkC, e);
            e->state = 0;
            Mechanism_SwapModel_80090F34(obj->model, e->unkE, e->unkE, e->unk10);
        }
        break;
    }

    return 0;
}

s32 Mechanism_BoxOccupied_80090834(s32 checkMonkeys, RoomObj *obj) {
    RoomObj *list;
    RoomObj *box;
    s32 i;
    s32 dx;
    s32 dz;

    if (RoomObj_ContainsPoint_800909FC(obj, D_800EC2A0_player.posX, D_800EC2A0_player.posY, D_800EC2A0_player.posZ) != 0) {
        return 1;
    }

    if (D_800F5AE0_rcCar.active != 0) {
        if (RoomObj_ContainsPoint_800909FC(obj, D_800F5AE0_rcCar.posX, D_800F5AE0_rcCar.posY, D_800F5AE0_rcCar.posZ) != 0) {
            return 1;
        }
    }

    i = D_800EC410_game.roomObjCount - 1;
    if (i >= 0) {
        list = D_800EC410_game.roomObjs;
        do {
            box = &list[i];
            if (((u8)box->kind) == 1) {
                dx = box->x - obj->x;
                if ((dx < 0 ? -dx : dx) < box->sizeX + obj->sizeX) {
                    dz = box->z - obj->z;
                    if ((dz < 0 ? -dz : dz) < box->sizeZ + obj->sizeZ) {
                        if (box->y >= obj->y - obj->sizeY && obj->y >= box->y) {
                            return 1;
                        }
                    }
                }
            }
        } while (--i >= 0);
    }

    if (checkMonkeys == 0) {
        return 0;
    }

    for (i = 0; i < 8; i++) {
        if (D_800E55C0_monkeys[i].state == 4) {
            if (RoomObj_ContainsPoint_800909FC(obj, D_800E55C0_monkeys[i].posX, D_800E55C0_monkeys[i].posY, D_800E55C0_monkeys[i].posZ) != 0) {
                return 1;
            }
        }
    }

    return 0;
}

int RoomObj_ContainsPoint_800909FC(RoomObj *bounds, int x, int y, int z)
{
    if (x <= bounds->x + bounds->sizeX &&
        x >= bounds->x - bounds->sizeX &&
        z <= bounds->z + bounds->sizeZ &&
        z >= bounds->z - bounds->sizeZ &&
        y >= bounds->y - bounds->sizeY &&
        y <= bounds->y) {
        return 1;
    }

    return 0;
}

// Mechanism init paired with Mechanism_TouchTurnerUpdate_80090ADC in 14 handler tables: sets unk12 = -1, clears rate, turn and state, and sets turnMax = the box's sizeY * 2.
s32 Mechanism_TouchTurnerInit_80090A88(TouchTurnerMech *e) {
    s32 idx;
    RoomObj *table;
    RoomObj *obj;

    idx = e->roomObj;
    table = D_800EC410_game.roomObjs;
    e->unk12 = -1;
    e->rate = 0;
    e->turn = 0;
    e->state = 0;
    obj = (RoomObj *)((u8 *)table + idx * 0x38);
    e->turnMax = (s16) (obj->sizeY * 2);
    return 0;
}

// Mechanism update paired with Mechanism_TouchTurnerInit_80090A88: while the box is touched (contact >= 0) raises the rate by 0x60 (max 0xB4), else lets it fall back; accumulates it into turn (+0x16, capped at turnMax; readers include Mechanism_CountRiseUpdate_8008F61C (seen in room 0x15) and the Frozen Ocean and Specter's factory Mechanism_CountMoveUpdate (seen in rooms 0x1D, 0x3B, 0x3C), all in the running game) and turns up to four models unk8[1..4], 0x100 apart, about x or z by sub-type 0x37-0x3A.
// It builds turn speed only while something touches its box; when released it keeps turning briefly, then winds
// turn back to 0. Was TouchWheel. In game (room 0x2A, in-game check 2026-10-08) what moves as turn rises is a tall
// wooden structure that tips from upright to flat; the round spoked object beside it does not move. A help letter speaks
// of a "round handle that looks like a big cogwheel" turned with the Stun Club and the right stick (PAL .bin 0x2BF6EC /
// 0x2BF71D); it is room 0x2A's letter, message 72 (seen in PCSX-Redux, in-game tests round 14). Room 0x2A's entry turns models 0x2E-0x31 (46-49 in
// the in-game run). Room 0x08's two (sub-types 0x37 / 0x3A) beside its "strange device ... Use the Stun Club to hit" letter (message 41, PAL .bin 0x2ADA08) are the room data's (entry 0: object 47, models 66-69; entry 1: object 48, models 62-65), updated every frame; touching object 47 turns only its own device (seen in PCSX-Redux, in-game tests round 14).
s32 Mechanism_TouchTurnerUpdate_80090ADC(TouchTurnerMech *e) {
    SVECTOR rot;
    RoomObj *obj;
    s16 i;
    s16 delta;
    s32 ang;

    obj = &D_800EC410_game.roomObjs[e->roomObj];
    if (obj->contact >= 0) {
        e->rate += 0x60;
        if (e->rate >= 0xB5) {
            e->rate = 0xB4;
        }
    } else if (e->rate > 0) {
        delta = (s16) (e->rate / 100) * 8 + 8;
        e->rate -= delta;
    } else if (e->turn > 0) {
        e->rate = -0x10;
    } else {
        e->rate = 0;
        e->turn = 0;
    }

    e->turn += e->rate;
    if (e->turnMax < e->turn) {
        e->turn = e->turnMax;
    }

    // unk8[0] is the sub-type (0x37-0x3A: axis x or z and direction), unk8[1..4] the four room models turned
    for (i = 0; i < 4; i++) {
        if (e->unk8[i + 1] >= 0) {
            ang = (i << 8) + 0x80;
            rot.vz = 0;
            rot.vy = 0;
            rot.vx = 0;

            switch (e->unk8[0]) {
            case 0x38:
                rot.vx = -ang - e->turn;
                while (rot.vx < -0x400) {
                    rot.vx += 0x400;
                }
                while (rot.vx > 0) {
                    rot.vx -= 0x400;
                }
                break;
            case 0x37:
                rot.vx = e->turn + ang;
                while (rot.vx > 0x400) {
                    rot.vx -= 0x400;
                }
                while (rot.vx < 0) {
                    rot.vx += 0x400;
                }
                break;
            case 0x39:
                rot.vz = -ang - e->turn;
                while (rot.vz < -0x400) {
                    rot.vz += 0x400;
                }
                while (rot.vz > 0) {
                    rot.vz -= 0x400;
                }
                break;
            case 0x3A:
                rot.vz = e->turn + ang;
                while (rot.vz > 0x400) {
                    rot.vz -= 0x400;
                }
                while (rot.vz < 0) {
                    rot.vz += 0x400;
                }
                break;
            }

            RotMatrixZYX(&rot, (MATRIX *)D_800B4E24_roomModels[e->unk8[i + 1]].rotOrMtx);
        }
    }

    return 0;
}

int CaughtTrigger_Init_80090E4C(char *a0) {
    *(short *)(a0 + 2) = 0;
    *(short *)(a0 + 6) = 0;
    *(short *)(a0 + 0x16) = 0;
    CaughtTrigger_Update_80090E74((CaughtTriggerMech *)a0);
    return 0;
}

// Triggers entry `target` once the caught-monkey count reaches `threshold`, and keeps the count in `count` (+0x16).
s32 CaughtTrigger_Update_80090E74(CaughtTriggerMech *trig) {
    s32 count;
    s32 caught;
    s16 need;

    if (trig->fired != 0) {
        return 0;
    }

    if (trig->countMode == 0) {
        caught = Monkey_RoomCaughtCheck_80097534(&count);
        need = trig->threshold;
        if ((need < 0 && caught != 0) || (count >= need && need >= 0)) {
            Mechanism_Trigger_8008FD10(trig->target, (Mechanism *)trig);
            trig->fired = 1;
        }
    } else {
        count = Stage_CountCaughtMonkeys_800975E4();
        if (count >= trig->threshold) {
            Mechanism_Trigger_8008FD10(trig->target, (Mechanism *)trig);
            trig->fired = 1;
        }
    }

    trig->count = count;
    return 0;
}

// arg2 and arg3 are only guards: the model is bound when both (and model) are >= 0.
s32 Mechanism_SwapModel_80090F34(s16 model, s16 mesh, s16 arg2, s16 arg3) {
    if (arg2 >= 0 && arg3 >= 0 && model >= 0) {
        RoomModel_BindFromTable_80015CE8(&D_800B4E24_roomModels[model], mesh);
    }

    return 0;
}
