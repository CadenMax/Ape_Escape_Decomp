// buzz_attack.c: the Buzz Attack races: the goal, the monkey hit shapes, the minimap and the camera,
// 0x8013D000-0x8013D72C, Mechanism_RaceGoalInit_8013D000 .. BuzzAttack_CameraHook_8013D5C4 in address order (5
// functions). One of the developers' original files, recovered from the link layout: it opens the module, at its
// load address; its object's data (0x8013D72C-0x8013D770) follows, and this linker puts each object's data right
// behind its code, so the data closes the object (build/tu-map/bns.tsv). Every object starts 16-aligned here, so
// only 2 of its function starts could begin an object unseen (16-aligned, no padding before them); none of them
// shows anything either way, so it is one file as far as the layout shows. The file name is ours: no string in the
// module names a source file. It builds in 2 parts (docs/build.md), because no single setting of this build
// reproduces the whole file: most of it with GCC 2.8.1 -O2 -G0 and gas; BuzzAttack_AddMonkeyHitShapes_8013D290: GCC
// 2.8.1 -O2 -G0 -mhard-float with gas.
#include "ctx.h"
#include "roomobj.h"
#include "game.h"
#include "monkey.h"
#include "player.h"
#include "tag24.h"
#include "camera.h"

#define ABS(x) ((x) < 0 ? -(x) : (x))

#define SP ((ScratchPad *)0x1F800000)

typedef struct Eff {
    s32 x;                              // 0x00 CollisionShape.x
    s32 y;                              // 0x04 CollisionShape.y
    s32 z;                              // 0x08 CollisionShape.z
    u8 padC[0xC];
    SVECTOR unk18;
    s16 radius;                         // 0x20 CollisionShape.radius
    u8 pad22[2];
    s16 unk24;
    s16 flags;                          // 0x26 CollisionShape.flags
} Eff;

// A textured sprite with its own draw-mode word (len 5).
typedef struct MapSprt {
    u8 tag[3], len;     // 0x00
    u32 mode;           // 0x04
    u8 r, g, b, code;   // 0x08
    union {
        struct {
            s16 x, y;
        } s;

        u32 w;
    } xy;               // 0x0C

    u16 uv;             // 0x10
    u16 clut;           // 0x12
    u32 wh;             // 0x14
} MapSprt;

typedef struct Obj {
    s8 pad0[0xA]; // 0x000
    s16 eyeX;                           // 0x0A CameraActor.eye.vx
    s16 unkC; // 0x00C
    s16 eyeZ;                           // 0x0E CameraActor.eye.vz
    s16 unk10; // 0x010
    s8 pad12[2]; // 0x012
    s32 unk14; // 0x014
    s32 unk18; // 0x018
    s32 unk1C; // 0x01C
    s32 unk20; // 0x020
    s32 unk24; // 0x024
    s32 unk28; // 0x028
    s32 unk2C; // 0x02C
    s32 unk30; // 0x030
} Obj;

typedef struct ScratchPad {
    u16 eyeTargetX;                     // eye target x (Camera_EaseEye_80047484)
    u16 eyeTargetY;                     // eye target y
    u16 eyeTargetZ;                     // eye target z
    u8 pad06[2]; // 0x06
    u16 atTargetX;                      // look-at target x (Camera_EaseAt_80047578)
    u16 atTargetY;                      // look-at target y
    u16 atTargetZ;                      // look-at target z
    u8 pad0E[2]; // 0x0E
    u16 focusX;                         // focus x
    u16 focusY;                         // focus y
    u16 focusZ;                         // focus z
    u8 pad16[0x48 - 0x16]; // 0x16
    u16 eyeToFocusX;                    // eye-to-focus vector x (focus - eye, y 0), normalized in place by VectorNormalSS
    u16 eyeToFocusY;                    // see eyeToFocusX (set 0)
    u16 eyeToFocusZ;                    // see eyeToFocusX; eyeTargetZ = focusZ - eyeToFocusZ / 3
} ScratchPad;

extern Game D_800EC410_game;
extern s32 D_800EC2C4_playerPosX;
extern s32 D_800EC2CC_playerPosZ;
extern Monkey D_800E55C0_monkeys[8];
extern Player D_800EC2A0_player;
extern void *D_800EC414_gamePrim;
extern CamZoneBox D_800E6980_camZoneBox;

extern void Game_Transition_8005D130(s32, s32, s32);
extern Eff *Collision_AllocShape_80072280(void);
extern void Collision_Set_80071EA4(s32, void *, void *);
extern void Camera_GetAimPoint_8004B914(Obj *, s32, SVECTOR *);
extern void Camera_EaseAt_80047578(Obj *, s32, s32, s32);
extern void VectorNormalSS(u16 *, u16 *);
extern void Camera_EaseEye_80047484(Obj *, s32, s32, s32);

static inline void addp(void *ot, void *p) { u32 t = getaddr24(ot); setaddr24m(ot, (u32)p << 8); setaddr24(p, t); }

s32 BuzzAttack_AddMonkeyHitShapes_8013D290(s32 kind, s32 idx);

// ---- Mechanisms -----------------------------------------------------------

// Race finish-line mechanism init (room 0x13 table entry 1, room 0x24 entry 0): zeroes state and unk16.
s32 Mechanism_RaceGoalInit_8013D000(Mechanism *spawn) {
    spawn->state = 0;
    spawn->unk16 = 0;
    return 0;
}

// BuzzAttack_AddMonkeyHitShapes_8013D290: Declared with an s16 index: the call sign-extends i (sll/sra), while the definition takes s32.
// Race goal box (centre unk8/unkC, half sizes unkE/unk10). State 0: Spike inside -> state 1, entrance 2,
// Game_Transition(0x12) and kind-0xF shapes on every state-4 monkey; else a state-4 monkey inside -> state 2,
// unk14 = its index, kind-0xE shape on it. State 1 repeats the 0xF shapes every frame; states 2/3 the 0xE
// shape on monkey unk14, and in state 2 Spike reaching the box -> state 3, Game_Transition(0x1A).
s32 Mechanism_RaceGoalUpdate_8013D010(Mechanism *s) {
    Monkey *m;
    s32 i;

    switch (s->state) {
    case 0:
        if (ABS(D_800EC2CC_playerPosZ - s->unkC) < s->unk10 && ABS(D_800EC2C4_playerPosX - s->unk8) < s->unkE) {
            s->state = 1;
            D_800EC410_game.entrance = 2;
            Game_Transition_8005D130(0x12, D_800EC410_game.room, 2);
            ((s32 (*)(s32, s16))BuzzAttack_AddMonkeyHitShapes_8013D290)(0xF, -1);
            break;
        }

        for (i = 0; i < 8; i++) {
            m = &D_800E55C0_monkeys[i];
            if (m->state == 4 && ABS(m->posZ - s->unkC) < s->unk10 && ABS(m->posX - s->unk8) < s->unkE) {
                s->state = 2;
                s->unk14 = i;
                ((s32 (*)(s32, s16))BuzzAttack_AddMonkeyHitShapes_8013D290)(0xE, i);
                break;
            }
        }
        break;
    case 1:
        ((s32 (*)(s32, s16))BuzzAttack_AddMonkeyHitShapes_8013D290)(0xF, -1);
        break;
    case 2:
        if (ABS(D_800EC2CC_playerPosZ - s->unkC) < s->unk10 && ABS(D_800EC2C4_playerPosX - s->unk8) < s->unkE) {
            s->state = 3;
            Game_Transition_8005D130(0x1A, D_800EC410_game.room, D_800EC410_game.entrance);
        }
    case 3:
        ((s32 (*)(s32, s16))BuzzAttack_AddMonkeyHitShapes_8013D290)(0xE, s->unk14);
        break;
    }

    return 0;
}

// ---- Buzz Attack ----------------------------------------------------------

// Adds a collision shape of `kind` (0xE/0xF), radius 0x200, at monkey idx, or at every state-4 monkey when idx < 0,
// hit-tested against Spike. The else branch indexes the array directly: an `m` local flips v0/v1.
// Collision_UpdateAttack runs kinds 0xE/0xF without damage: it only stamps contact 0xE0000000 / 0xF0000000 on the
// body they touch. RaceGoalUpdate passes 0xF (all monkeys) once Spike reaches the goal box and 0xE (one
// monkey) once a monkey in state 4 reaches it first.
s32 BuzzAttack_AddMonkeyHitShapes_8013D290(s32 kind, s32 idx) {
    SVECTOR dir;
    Eff *e;
    Monkey *m;
    s32 i;

    dir.vx = 0x1000;
    dir.vz = 0;
    dir.vy = 0;

    if (idx < 0) {
        for (i = 0; i < 8; i++) {
            m = &D_800E55C0_monkeys[i];
            if (m->state == 4) {
                e = Collision_AllocShape_80072280();
                if (e != 0) {
                    e->unk18 = dir;
                    e->x = m->posX;
                    e->y = m->posY;
                    e->z = m->posZ;
                    e->radius = 0x200;
                    e->unk24 = 0;
                    e->flags = 0;
                    Collision_Set_80071EA4(kind, e, &D_800EC2A0_player);
                }
            }
        }
    } else {
        e = Collision_AllocShape_80072280();
        if (e != 0) {
            e->unk18 = dir;
            e->x = D_800E55C0_monkeys[idx].posX;
            e->y = D_800E55C0_monkeys[idx].posY;
            e->z = D_800E55C0_monkeys[idx].posZ;
            e->radius = 0x200;
            e->unk24 = 0;
            e->flags = 0;
            Collision_Set_80071EA4(kind, e, &D_800EC2A0_player);
        }
    }

    return 0;
}

// Race minimap: Spike's and monkey 0's markers over a map sprite, at two layouts (mode 0 / other).
// addp is the Briefing_DrawBlinkSprite idiom (setaddr24m on the OT): addPrim24 swaps t2/t4.
void BuzzAttack_DrawMinimap_8013D424(s32 mode) {
    MapSprt *p;
    u32 *ot;
    s32 bx, by, mx, my;

    ot = &D_800EC410_game.db[D_800EC410_game.bufIdx].otTerm;
    p = D_800EC410_game.prim;

    if (mode == 0) {
        mx = 0x124;
        my = 0x64;
        bx = 0x140;
        by = 0xA4;
    } else {
        mx = 0x104;
        my = 0x64;
        bx = 0x128;
        by = 0x88;
    }

    p->len = 5;
    p->mode = 0xE1000226;
    p->code = 0x65;
    p->wh = 0x80008;
    p->uv = 0xF860;
    p->clut = 0x3F9B;
    p->xy.s.x = bx + (D_800EC2A0_player.posX >> 8);
    p->xy.s.y = by - (D_800EC2A0_player.posZ >> 8);
    addp(ot, p);
    p++;
    p->len = 5;
    p->mode = 0xE1000226;
    p->code = 0x65;
    p->wh = 0x80008;
    p->uv = 0xF868;
    p->clut = 0x3F9B;
    p->xy.s.x = bx + (D_800E55C0_monkeys[0].posX >> 8);
    p->xy.s.y = by - (D_800E55C0_monkeys[0].posZ >> 8);
    addp(ot, p);
    p++;
    p->xy.w = (my << 16) | mx;
    p->len = 5;
    p->mode = 0xE1000226;
    p->code = 0x65;
    p->clut = 0x3FDB;

    if (mode == 0) {
        p->wh = 0x800040;
        p->uv = 0x8000;
    } else {
        p->wh = 0x600060;
        p->uv = 0xA000;
    }

    addp(ot, p);
    p++;
    D_800EC414_gamePrim = p;
}

// Camera motion hook D_800AF220_camMotionHooks[7]: the same C as PrimitiveBeach_CameraHook_8013D000.
// at = Spike with y - 0x100; eye target x = 7/8 of the way from Spike to Camera_GetAimPoint point 2,
// y = that point's y - the zone box half height, z = Spike z - (unit eye-to-Spike XZ vector).z / 3.
void BuzzAttack_CameraHook_8013D5C4(Obj *cam) {
    SVECTOR aim;

    SP->focusX = D_800EC2A0_player.posX;
    SP->focusY = D_800EC2A0_player.posY;
    SP->focusZ = D_800EC2A0_player.posZ;
    Camera_GetAimPoint_8004B914(cam, 2, &aim);
    aim.vy += D_800E6980_camZoneBox.half.vy;
    SP->atTargetX = SP->focusX;
    SP->atTargetY = D_800EC2A0_player.posY - 0x100;
    SP->atTargetZ = SP->focusZ;
    Camera_EaseAt_80047578(cam, 6, 6, 6);
    SP->eyeTargetX = (aim.vx * 7 + (s16) SP->focusX) / 8;
    SP->eyeTargetY = aim.vy - D_800E6980_camZoneBox.half.vy * 2;
    SP->eyeToFocusX = SP->focusX - cam->eyeX;
    SP->eyeToFocusY = 0;
    SP->eyeToFocusZ = SP->focusZ - cam->eyeZ;
    VectorNormalSS(&SP->eyeToFocusX, &SP->eyeToFocusX);
    SP->eyeTargetZ = SP->focusZ - (s16) SP->eyeToFocusZ / 3;
    Camera_EaseEye_80047484(cam, 6, 6, 6);
}
