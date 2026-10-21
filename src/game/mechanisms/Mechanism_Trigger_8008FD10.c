#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

extern void SwingDoor_RotateBox_8008EDDC(RoomObj *, s16, s32);
extern void Sound_PlaySEAt_80087AF8(s32, RoomObj *);
extern void Mechanism_SwapModel_80090F34(s32, s32, s32, s32);
extern void Mechanism_EnableChain_80090310(Mechanism *);
extern void Sound_PlaySE_800878D0(s32);
extern void func_801414A0(Mechanism *);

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
        Mechanism_SwapModel_80090F34(e->model, x, x, y);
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
