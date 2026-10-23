// room_obj.c: the room objects (setup from the room file, the per-frame update through the kind handlers, the
// handlers themselves: fall, push block, path lerp, orbit, turntable, path step, area push, externally moved;
// moving and rotating whatever rides one, spinning their models, probing the ground, the link nodes that
// trigger them, resetting to the base position, probing a point), 0x80088750-0x8008C0D8, RoomObjs_Init ..
// RoomObj_ProbePoint in address order. One of the developers' original files, recovered from the link layout:
// nop padding closes the text on both sides (3 words after Sound_MarkPlayedThisFrame, 2 before
// Mem_GetBufBelowBumpPtrVar at 0x8008C0E0); its rodata (jump tables from jtbl_800A6390) starts on a 16-byte
// boundary after 8 bytes of padding and ends in 8 bytes of padding before 0x800A6420, and its data
// (D_800B3400_roomObjScratch, the handler table D_800B3404_roomObjHandlers ..) starts on a 16-byte boundary
// after 8 bytes of padding (build/tu-map/main.tsv). The map rates this row "medium": six 16-aligned function
// starts inside it (RoomObjKind03_Orbit, RoomObjKind06_Turntable and RoomObjKind09_AreaPush among them, where
// the name family changes) have no data on either side to rule a hidden boundary in or out. The file name is
// ours, from the RoomObj prefix; no string names it. It builds in two parts: RoomObjs_Update needs
// -mhard-float (the loop-invariant hoisting pin), the rest the default register count
// (tools/compiler_assignments.json).
#include "ctx.h"
#include "game.h"
#include "roommodel.h"
#include "roomobj.h"
#include "player.h"
#include "rccar.h"

// A RoomObj (include/roomobj.h) as RoomObjs_Init_80088750 reads it (positions unsigned, kind as its low byte).
typedef struct RoomObjU {
    u16 x;                              // RoomObj.x (include/roomobj.h:14)
    u16 y;                              // RoomObj.y (include/roomobj.h:15)
    u16 z;                              // RoomObj.z (include/roomobj.h:16)
    s16 pad6[3];
    s16 phase;                          // RoomObj.phase (include/roomobj.h:20)
    s16 model;                          // RoomObj.model (include/roomobj.h:27)
    s16 shape;                          // RoomObj.shape (include/roomobj.h:28)
    u8 kind;                            // RoomObj.kind (u8 here: the low byte) (include/roomobj.h:29)
    u8 unk13;
    s16 unk14[2];
    u16 flags;                          // RoomObj.flags (include/roomobj.h:32)
    s16 radius;                         // RoomObj.radius (include/roomobj.h:33)
    s16 unk1C;
    s16 contact;                        // RoomObj.contact (include/roomobj.h:42)
    s16 areaMask;                       // RoomObj.areaMask (include/roomobj.h:43)
    s16 pad22[4];
    s16 unk2A;
    s16 unk2C;
    s16 unk2E;
    s16 link;                           // RoomObj.link (include/roomobj.h:61)
    s16 unk32;
    s16 unk34;
    s16 unk36;
} RoomObjU;

// The Game block (include/game.h) from +0x8000, as RoomObjs_Init_80088750 reaches it: the room objects and their count.
typedef struct {
    u8 pad[0x214];
    RoomObjU *roomObjs;                 // Game.roomObjs (game.h:156)
    u8 pad8218[0x28C - 0x218];
    s16 roomObjCount;                   // Game.roomObjCount (game.h:185)
} GameHiObjs;

// The ground hit record at 0x1F8003F0 (Ground_GetHeight_80043420 fills it), as RoomObjKind00_Fall reads it.
typedef struct GroundHitS {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
} GroundHitS;

// A position or move as three s16.
typedef struct Vec3s16 {
    s16 x;
    s16 y;
    s16 z;
} Vec3s16;

// A path node, Game.pathNodes[i].
typedef struct PathNode {
    s16 x;                              // node position x
    s16 y;                              // node position y
    s16 z;                              // node position z
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 duration;                       // segment length in units of 2 frames: kind 2 lerps toward this node over duration * 2 frames; a node reached with duration <= 0 is passed at once (base set to it, target = its next)
    s16 next;                           // index of the next path node
} PathNode;

// A RoomObj (include/roomobj.h) as RoomObjKind08_PathStep_80089E4C reads it (x unsigned, shape and kind as low bytes, the rest signed).
typedef struct PathStepObj {
    u16 x;                              // RoomObj.x (include/roomobj.h:14)
    s16 y;                              // RoomObj.y (include/roomobj.h:15)
    s16 z;                              // RoomObj.z (include/roomobj.h:16)
    s16 sizeX;                          // RoomObj.sizeX (include/roomobj.h:17)
    s16 sizeY;                          // RoomObj.sizeY (include/roomobj.h:18)
    s16 sizeZ;                          // RoomObj.sizeZ (include/roomobj.h:19)
    s16 phase;                          // RoomObj.phase (include/roomobj.h:20)
    s16 model;                          // RoomObj.model (include/roomobj.h:27)
    u8 shape;                           // RoomObj.shape (u8 here: the low byte) (include/roomobj.h:28)
    u8 pad11;
    u8 kind;                            // RoomObj.kind (u8 here: the low byte) (include/roomobj.h:29)
    u8 pad13;
    s16 colFlags;                       // RoomObj.colFlags (include/roomobj.h:30)
    s16 surface;                        // RoomObj.surface (include/roomobj.h:31)
    s16 flags;                          // RoomObj.flags (include/roomobj.h:32)
    s16 radius;                         // RoomObj.radius (include/roomobj.h:33)
    s16 unk1C;
    s16 contact;                        // RoomObj.contact (include/roomobj.h:42)
    s16 areaMask;                       // RoomObj.areaMask (include/roomobj.h:43)
    s16 unk22;
    s16 baseX;                          // RoomObj.baseX (include/roomobj.h:49)
    s16 baseY;                          // RoomObj.baseY (include/roomobj.h:50)
    s16 baseZ;                          // RoomObj.baseZ (include/roomobj.h:51)
    s16 unk2A;
    s16 unk2C;
    s16 unk2E;
    s16 link;                           // RoomObj.link (include/roomobj.h:61)
    s16 unk32;
} PathStepObj;

// The ground hit record at 0x1F8003F0, as RoomObj_ProbeGround_8008B484 reads it (shape unsigned).
typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    u16 unk8;
} GroundHitU;

// A link node, Game.links[i].
typedef struct {
    s16 type;                           // link node type: 3 = trigger letter (RoomObj_LinkTrigger), 5 = path switch
    s16 letter;                         // letter code: RoomObj_LinkTrigger_8008BA60 switches on 'A' (no-op), 'M', 'T', 'C', 'S', 'Z'; type 5 tests 'P' (0x50)
    s16 unk4;
    s16 unk6;
    u16 unk8;
    u16 unkA;
    s16 unkC;
    s16 next;                           // index of the next link node, < 0 = end of chain
} LinkNode;

// A link node as RoomObj_LinkTrigger_8008BA60 reads it (all signed).
typedef struct {
    s16 type;                           // link node type: 3 = trigger letter (RoomObj_LinkTrigger), 5 = path switch
    s16 letter;                         // letter code: RoomObj_LinkTrigger_8008BA60 switches on 'A' (no-op), 'M', 'T', 'C', 'S', 'Z'; type 5 tests 'P' (0x50)
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 next;                           // index of the next link node, < 0 = end of chain
} LinkNodeS;

// The Game block (include/game.h) from +0x8000 (D_800F4410_gameHi) as RoomObj_RunLinks_8008B8D8 reads it.
typedef struct {
    u8 pad0[0x214];
    RoomObj *roomObjs;                  // Game.roomObjs (game.h:156)
    u8 pad218[4];
    PathNode *pathNodes;                // Game.pathNodes (game.h:158)
    LinkNode *links;                    // Game.links (game.h:159)
} GameHiLinks;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;
extern s32 D_800B3444_kind13Obj;
extern s32 D_800B3448_pushBlockSeTimer;
extern RoomObj *D_800B3400_roomObjScratch;
extern s32 D_800B3440_roomObjIdx;
extern Player D_800EC2A0_player;
extern RCCar D_800F5AE0_rcCar;
extern s16 D_800EC2F8_playerFloorObj;
extern GameHiLinks D_800F4410_gameHi;

s16 RoomObj_AreaMask_80088ACC(RoomObj *obj);
s32 RoomObj_MoveRiders_8008AB4C(RoomObj *obj, Vec3s16 *delta, s16 id);
s32 RoomObj_RotateRiders_8008AC90(RoomObj *obj, SVECTOR *center, s16 id);
s32 RoomObj_RotateRiderPos_8008ADF4(RoomObj *obj, SVECTOR *center, SVECTOR *rel, s32 *out);
s32 RoomObj_SpinDelta_8008B078(s16 rate, s16 phase);
s32 RoomObj_SpinModel_8008B140(RoomObj *a);
s32 RoomObj_StepSpin_8008B308(RoomObj *obj);
s32 RoomObj_ProbeGround_8008B484(RoomObj *box, s16 offX, s16 offZ, u16 *outY);
s32 RoomObj_RunLinks_8008B8D8(RoomObj *obj, s16 id);
s32 RoomObj_LinkTrigger_8008BA60(RoomObj *a, LinkNodeS *n, s32 dist, s16 id);
s32 RoomObj_ResetToBase_8008BE94(RoomObj *obj);
s32 RoomObj_ProbePoint_8008BF2C(RoomObj *obj, SVECTOR *out);
extern void Matrix_FromScale_800147F0(SVECTOR *, MATRIX *);
extern void func_8013FC00(s32);
extern void (*D_800B3404_roomObjHandlers[])(RoomObj *, s16);
extern s32 Ground_GetHeight_80043420(s32 arg0, s32 arg1, s32 arg2);
extern void Sound_PlaySE_800878D0(s32);
extern s32 rsin(s32);
extern s32 rcos(s32);
extern void RotMatrixZYX(SVECTOR *, MATRIX *);
extern s32 ratan2(s32 arg0, s32 arg1);
extern s32 Vec_Length_80046638(s32 arg0, s32 arg1, s32 arg2);
extern void Player_SetSegment_80066EEC(PathStepObj *, s16 *);
extern void Player_SetClimb_80066E88(s32, s32, s32, s32, s32, s32);
extern void func_8013FC18(s16, s16);
extern void Camera_MoveCurrent_800476B0(s16, s16, s16);
extern void Player_SetState_80064268(s32);
extern int abs(int);

// ---- Setup and update ----------------------------------------------------

s32 RoomObjs_Init_80088750(void) {
    SVECTOR v;
    RoomModel *n;
    s32 i;
    s32 k;
    s32 r;
    s32 c;
    s32 d;
    s16 res;
    u8 *b;
    s32 o8;

    D_800B3448_pushBlockSeTimer = 0;
    b = (u8 *)&D_800EC410_game;
    o8 = 0x8000;

    for (i = D_800EC410_game.roomObjCount - 1; i >= 0; i--) {
        GameHiObjs *g = (GameHiObjs *)(b + o8);
        if (g->roomObjs[i].flags & 0x8000) {
            res = 0;
        } else if (g->roomObjs[i].kind != 0 && g->roomObjs[i].kind != 9) {
            res = 0x1111;
        } else {
            res = RoomObj_AreaMask_80088ACC((RoomObj *)&g->roomObjs[i]);
        }

        g->roomObjs[i].areaMask = res;
        // do/while(0): stops the constant 3 being hoisted into a saved register for the loop; needed for the byte match
        // (goto next = continue; a plain continue would bind to the do/while)
        do { if ((g->roomObjs[i].flags & 0xF) == 3) goto next; } while (0);

        if (g->roomObjs[i].model >= 0) {
            { s32 b = (s32)D_800B4E24_roomModels; n = (RoomModel *)(g->roomObjs[i].model * 32 + b); }
            n->posX = g->roomObjs[i].x;
            n->posY = g->roomObjs[i].y;
            n->posZ = g->roomObjs[i].z;
        }

        k = g->roomObjs[i].kind;
        if (k >= 3 && k < 7) {
            r = g->roomObjs[i].unk1C;
            c = g->roomObjs[i].phase * r / 180;
            g->roomObjs[i].phase = c;
            d = r * 2;
            g->roomObjs[i].unk1C = d;

            if (k == 5) {
                g->roomObjs[i].unk32 = c / 5;
                g->roomObjs[i].unk34 = d / 5;
            } else if (3 == k) {
                g->roomObjs[i].unk2A *= 2;
                g->roomObjs[i].unk2C *= 2;
                g->roomObjs[i].unk2E *= 2;
                g->roomObjs[i].unk36 = 0;
            }
        } else if (k == 8 || k == 12 || k == 14) {
            g->roomObjs[i].unk32 = g->roomObjs[i].phase;

            if (k == 12) {
                { RoomObjU *t = g->roomObjs;
                v.vx = 0;
                v.vy = 0;
                v.vz = 0;
                Matrix_FromScale_800147F0(&v, (MATRIX *)D_800B4E24_roomModels[t[i].model].rotOrMtx); }
            }
        } else if (k == 13) {
            func_8013FC00(i);
            D_800B3444_kind13Obj = i;
        } else if (k == 2) {
            g->roomObjs[i].unk2A *= 2;
            g->roomObjs[i].unk2C *= 2;
            g->roomObjs[i].unk2E *= 2;
            g->roomObjs[i].unk36 = 0;
        }

    next:;
    }

    return 0;
}

// Returns D_800B3444_kind13Obj, the index of the kind-13 room object RoomObjs_Init handed to the stage module.
// RoomObj_Kind13Index_80088A84 - verified byte-identical
int RoomObj_Kind13Index_80088A84(void) {
    return D_800B3444_kind13Obj;
}

// Quadrant bit for a point relative to the origin: 1 (x<0,z<0), 0x1000 (x<0), 0x10 (z<0), 0x100 (both >= 0); RoomObj_AreaMask ORs it over the footprint corners and Ground_FindFloor_8004D8E0 tests a point's bit against areaMask.
s32 RoomObj_QuadrantBit_80088A94(s16 x, s16 z) {
    if (x < 0) {
        if (z < 0) {
            return 1;
        }

        return 0x1000;
    }

    if (z < 0) {
        return 0x10;
    }

    return 0x100;
}

s16 RoomObj_AreaMask_80088ACC(RoomObj *obj) {
    s16 x;
    s16 z;
    s16 dx;
    s16 dz;
    s16 xp;
    s16 zp;
    s16 ret;

    x = obj->x;
    dx = obj->sizeX;
    z = obj->z;
    dz = obj->sizeZ;
    xp = x + dx;
    zp = z + dz;
    ret = RoomObj_QuadrantBit_80088A94(xp, zp);
    ret |= RoomObj_QuadrantBit_80088A94((s16)(x - dx), zp);
    ret |= RoomObj_QuadrantBit_80088A94((s16)(x - dx), (s16)(z - dz));
    ret |= RoomObj_QuadrantBit_80088A94(xp, (s16)(z - dz));
    return ret;
}

s32 RoomObjs_Update_80088B98(void) {
    s32 i;
    u8 k;

    if (D_800EC410_game.freezeFlags & 8) {
        return 0;
    }

    for (i = D_800EC410_game.roomObjCount - 1; i >= 0; i--) {
        D_800B3440_roomObjIdx = i;

        if ((D_800EC410_game.roomObjs[i].flags & 0xF) == 3) {
            continue;
        }

        if ((D_800EC410_game.roomObjs[i].flags & 0xF) == 1) {
            if (D_800EC410_game.roomObjs[i].link >= 0) {
                RoomObj_RunLinks_8008B8D8(&D_800EC410_game.roomObjs[i], i);
            }

            continue;
        }

        *D_800B3400_roomObjScratch = D_800EC410_game.roomObjs[i];
        k = D_800B3400_roomObjScratch->kind;
        if (k < 2) {
            D_800EC410_game.floorIgnoreObj = i;
        }

        D_800B3404_roomObjHandlers[k](D_800B3400_roomObjScratch, i);
        RoomObj_RunLinks_8008B8D8(D_800B3400_roomObjScratch, i);
        D_800EC410_game.roomObjs[i] = *D_800B3400_roomObjScratch;
    }

    return 0;
}

// ---- Kind handlers -------------------------------------------------------

s32 RoomObjKind00_Fall_80088E58(RoomObj *obj) {
    GroundHitS *regs = (GroundHitS *)0x1F8003F0;
    SVECTOR probe;
    s16 h;
    s16 d;
    s16 t;

    if (obj->y >= 0xC01) {
        if (obj->model >= 0) {
            D_800B4E24_roomModels[obj->model].areaMask = 0;
        }

        return 0;
    }

    RoomObj_ProbePoint_8008BF2C(obj, &probe);
    D_800EC410_game.skipAreaFloor = 1;
    h = Ground_GetHeight_80043420(probe.vx, probe.vy, probe.vz);

    if (regs->unk8 == 1 && regs->unk0 < 0) {
        h = 0x7FFF;
    }

    if (obj->unk32 > 0) {
        if (obj->y >= h) {
            obj->unk1C = 0;
            obj->unk34 = 0;
            return 0;
        }

        t = --obj->unk32;
        d = (1 - (s16)(t % 2) * 2) * 32;

        if (obj->model >= 0) {
            D_800B4E24_roomModels[obj->model].posY += d;
        }

        obj->y += d;
        return 0;
    } else {
        u16 e = obj->unk1C + 8;
        obj->unk1C = e;

        if (obj->y + (s16)e > h) {
            d = h - obj->y;
            obj->unk1C = 0;
            obj->unk34 = 0;
        } else {
            d = e;
        }
    }

    if (obj->model >= 0) {
        D_800B4E24_roomModels[obj->model].posY += d;
    }

    obj->y += d;
    return 0;
}

// D_800B3404_roomObjHandlers[1], the kind-1 push block: falls with gravity (+0x10 per frame) to RoomObj_ProbeGround, sliding on by last frame's move (unk34/unk36) while the ground there is lower; while player stateFlags & 0xF0 == 0x70 and unk32 >= 0 it moves by the player's moveX/moveZ instead, halving the step until clear, with SE 0xAE (room 0xB) or 0xB1 (rooms 0xF, 0x65) at most every 0x18 frames. Below y 0xC00 it hides its model and switches to mode 1.
s32 RoomObjKind01_PushBlock_8008900C(RoomObj *obj, s16 id) {
    Vec3s16 move;
    s16 groundY;
    s16 aheadY;
    s16 dx;
    s16 dz;
    s16 t;

    move.z = 0;
    move.y = 0;
    move.x = 0;

    if (obj->y >= 0xC01) {
        if (obj->model >= 0) {
            D_800B4E24_roomModels[obj->model].areaMask = 0;
        }

        obj->flags = (obj->flags & 0x8000) | 1;
        return 0;
    }

    if (D_800B3448_pushBlockSeTimer > 0) {
        D_800B3448_pushBlockSeTimer--;
    }

    if (obj->unk32 < 0 || (D_800EC2A0_player.stateFlags & 0xF0) != 0x70) {
        RoomObj_ProbeGround_8008B484(obj, 0, 0, (u16 *)&groundY);

        if ((obj->unk34 != 0 || obj->unk36 != 0) &&
            (RoomObj_ProbeGround_8008B484(obj, obj->unk34, obj->unk36, (u16 *)&aheadY), groundY < aheadY)) {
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
        if (obj->y + t > groundY) {
            move.y = groundY - obj->y;
            if (move.y == 0) {
                move.z = 0;
                move.x = 0;
            }

            obj->unk1C = 0;
        }
    } else {
        move.x = D_800EC2A0_player.moveX;
        move.z = D_800EC2A0_player.moveZ;
        while (RoomObj_ProbeGround_8008B484(obj, move.x, move.z, (u16 *)&groundY) != 0) {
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
        if (groundY < obj->y + 0x20) {
            move.y = groundY - obj->y;
            obj->unk1C = 0;
        }

        if (D_800B3448_pushBlockSeTimer == 0) {
            D_800B3448_pushBlockSeTimer = 0x18;

            if (D_800EC410_game.room == 0xB) {
                Sound_PlaySE_800878D0(0xAE);
            } else if (D_800EC410_game.room == 0xF || D_800EC410_game.room == 0x65) {
                Sound_PlaySE_800878D0(0xB1);
            }
        }
    }

    if (obj->model >= 0) {
        D_800B4E24_roomModels[obj->model].posX += move.x;
        D_800B4E24_roomModels[obj->model].posY += move.y;
        D_800B4E24_roomModels[obj->model].posZ += move.z;
    }

    RoomObj_MoveRiders_8008AB4C(obj, &move, id);
    obj->x += move.x;
    obj->y += move.y;
    obj->z += move.z;
    obj->unk34 = move.x;
    obj->unk36 = move.z;
    obj->areaMask = RoomObj_AreaMask_80088ACC(obj);
    return 0;
}

s32 RoomObjKind02_PathLerp_800893A4(RoomObj *obj, s16 id) {
    Vec3s16 v;
    PathNode *node;
    s16 idx;
    s16 nx;
    s16 ny;
    s16 nz;
    s32 den;
    s32 dx;
    s32 dy;
    s32 dz;

    idx = obj->unk22;
    if (idx < 0) {
        return 0;
    }

    node = &((PathNode *)D_800EC410_game.pathNodes)[idx];
    den = node->duration * 2;
    dx = obj->phase * (node->x - obj->baseX) / den;
    dy = obj->phase * (node->y - obj->baseY) / den;
    dz = obj->phase * (node->z - obj->baseZ) / den;

    nx = obj->baseX + dx;
    ny = obj->baseY + dy;
    nz = obj->baseZ + dz;
    v.x = nx - obj->x;
    v.y = ny - obj->y;
    v.z = nz - obj->z;
    RoomObj_MoveRiders_8008AB4C(obj, &v, id);

    v.x = nx;
    v.y = ny;
    v.z = nz;
    RoomObj_RotateRiders_8008AC90(obj, (SVECTOR *)&v, id);

    if (obj->model >= 0) {
        D_800B4E24_roomModels[obj->model].posX = nx;
        D_800B4E24_roomModels[obj->model].posY = ny;
        D_800B4E24_roomModels[obj->model].posZ = nz;
        RoomObj_SpinModel_8008B140(obj);
    }

    obj->x = nx;
    obj->y = ny;
    obj->z = nz;
    obj->areaMask = RoomObj_AreaMask_80088ACC(obj);
    RoomObj_StepSpin_8008B308(obj);

    obj->phase++;
    obj->unk32++;

    if (obj->phase < node->duration * 2) {
        return 0;
    }

    obj->phase = 0;
    obj->unk22 = node->next;
    if (((PathNode *)D_800EC410_game.pathNodes)[obj->unk22].duration <= 0) {
        obj->baseX = ((PathNode *)D_800EC410_game.pathNodes)[obj->unk22].x;
        obj->baseY = ((PathNode *)D_800EC410_game.pathNodes)[obj->unk22].y;
        obj->baseZ = ((PathNode *)D_800EC410_game.pathNodes)[obj->unk22].z;
        obj->unk22 = ((PathNode *)D_800EC410_game.pathNodes)[obj->unk22].next;
        obj->unk32 = 0;
    } else {
        obj->baseX = node->x;
        obj->baseY = node->y;
        obj->baseZ = node->z;
    }

    return 0;
}

s32 RoomObjKind03_Orbit_800896D0(RoomObj *a, s16 id) {
    SVECTOR rot;
    Vec3s16 v;
    s16 type;
    s16 kind;
    s16 cx, cy, cz;
    s16 nx, ny, nz;
    s32 ang;
    s32 ang2;
    s16 c;
    s32 d;

    type = a->kind & 0xFF;
    kind = a->kind & 0xF00;

    if (a->unk22 < 0) {
        cx = a->x;
        cy = a->y;
        cz = a->z;
    } else {
        cx = D_800EC410_game.roomObjs[a->unk22].x;
        cy = D_800EC410_game.roomObjs[a->unk22].y;
        cz = D_800EC410_game.roomObjs[a->unk22].z;
    }

    ang = (a->phase << 12) / a->unk1C;

    if (type == 5) {
        ang2 = (a->unk32 << 12) / a->unk34;
    }

    if (kind == 0x100) {
        nx = cx + a->radius * rsin(ang) / 4096;

        if (type == 5) {
            d = rsin(ang2) / 32 - 0x80;
            ny = cy + d;
        } else {
            ny = cy;
        }

        nz = cz + a->radius * rcos(ang) / 4096;
    } else if (kind == 0x200) {
        nx = cx;
        ny = cy + a->radius * rcos(ang) / 4096;
        nz = cz + a->radius * rsin(ang) / 4096;
    } else {
        nx = cx + a->radius * rcos(ang) / 4096;
        ny = cy + a->radius * rsin(ang) / 4096;
        nz = cz;
    }

    v.x = nx - a->x;
    v.y = ny - a->y;
    v.z = nz - a->z;
    RoomObj_MoveRiders_8008AB4C(a, &v, id);
    v.x = nx;
    v.y = ny;
    v.z = nz;
    RoomObj_RotateRiders_8008AC90(a, (SVECTOR *)&v, id);

    if (a->model >= 0) {
        if (kind == 0x100) {
            D_800B4E24_roomModels[a->model].posX = nx;
            D_800B4E24_roomModels[a->model].posZ = nz;
        } else if (kind == 0x200) {
            D_800B4E24_roomModels[a->model].posY = ny;
            D_800B4E24_roomModels[a->model].posZ = nz;
        } else {
            D_800B4E24_roomModels[a->model].posX = nx;
            D_800B4E24_roomModels[a->model].posY = ny;
        }

        if (type == 4) {
            D_800B4E24_roomModels[a->model].posY -= a->sizeY;
        }

        if (RoomObj_SpinModel_8008B140(a) == 0 && kind == 0x100 && type == 3) {
            rot.vx = 0;
            rot.vy = ang;
            rot.vz = 0;
            RotMatrixZYX(&rot, (MATRIX *)D_800B4E24_roomModels[a->model].rotOrMtx);
        }
    }

    if (kind == 0x100) {
        a->x = nx;
        a->z = nz;
    } else if (kind == 0x200) {
        a->y = ny;
        a->z = nz;
    } else {
        a->x = nx;
        a->y = ny;
    }

    a->areaMask = RoomObj_AreaMask_80088ACC(a);
    RoomObj_StepSpin_8008B308(a);

    if ((a->kind & 0xF000) == 0) {
        c = a->phase + 1;
        a->phase = c;

        if (a->unk1C < c) {
            a->phase = c - a->unk1C;
        }

        if (type == 5) {
            c = a->unk32 + 1;
            a->unk32 = c;

            if (a->unk34 < c) {
                a->unk32 = c - a->unk34;
            }
        }
    } else {
        c = a->phase - 1;
        a->phase = c;

        if (c < 0) {
            a->phase = c + a->unk1C;
        }

        if (type == 5) {
            c = a->unk32 - 1;
            a->unk32 = c;

            if (c < 0) {
                a->unk32 = c + a->unk34;
            }
        }
    }

    return 0;
}

s32 RoomObjKind06_Turntable_80089BF0(RoomObj *obj, s16 id) {
    s32 ang;
    s32 ang2;
    s32 dist;
    s32 sc;
    s16 dx;
    s16 dy;
    s16 dz;

    ang = ratan2(D_800EC2A0_player.posZ - obj->z, D_800EC2A0_player.posX - obj->x);
    if (ang < 0) {
        ang += 0x1000;
    }

    if ((obj->kind & 0xF000) == 0) {
        sc = obj->unk1C;
        ang2 = ((((ang * sc) / 4096) + obj->phase) << 12) / sc;
    } else {
        sc = obj->unk1C;
        ang2 = ((((ang * sc) / 4096) - obj->phase) << 12) / sc;
    }

    dist = Vec_Length_80046638(D_800EC2A0_player.posX - obj->x, 0, D_800EC2A0_player.posZ - obj->z);
    dx = ((dist * rcos(ang)) / 4096) - ((dist * rcos(ang2)) / 4096);
    dz = ((dist * rsin(ang)) / 4096) - ((dist * rsin(ang2)) / 4096);
    dy = 0;

    if (dx == 0 && dz == 0) {
        obj->phase = obj->phase + 1;
    } else {
        obj->phase = 1;
    }

    if (D_800EC2A0_player.floorObj == id) {
        D_800EC2A0_player.posX += dx;
        D_800EC2A0_player.posY += dy;
        D_800EC2A0_player.posZ += dz;
    }

    return 0;
}

// RoomObjKind07_None_80089E44 - verified byte-identical
// D_800B3404_roomObjHandlers[7] room-object handler: stub that returns 0.
int RoomObjKind07_None_80089E44(void) {
    return 0;
}

s32 RoomObjKind08_PathStep_80089E4C(PathStepObj *obj, s16 id) {
    Vec3s16 d;
    SVECTOR r;
    u16 type;
    s32 t0;
    PathNode *node;
    Player *c;
    RCCar *c2;
    s16 cid;
    s16 x;
    s16 y;
    s16 z;

    if (obj->unk22 < 0) {
        return 0;
    }

    node = &((PathNode *)D_800EC410_game.pathNodes)[obj->unk22];
    t0 = obj->kind;
    x = node->x;
    y = node->y;
    z = node->z;
    d.x = x - obj->x;
    d.y = y - obj->y;
    d.z = z - obj->z;
    cid = id;
    RoomObj_MoveRiders_8008AB4C((RoomObj *)obj, &d, cid);
    type = t0;
    if (type == 0xE) {
        obj->baseX += d.x;
        obj->baseY += d.y;
        obj->baseZ += d.z;

        if (D_800EC410_game.playerMode == 6 && D_800EC2F8_playerFloorObj == cid) {
            Player_SetSegment_80066EEC(obj, &obj->baseX);
        }
    }

    if ((obj->shape == 0x3B || obj->shape == 0x59) && D_800EC410_game.playerMode == 5 && D_800EC2F8_playerFloorObj == id) {
        if (obj->shape == 0x3B) {
            Player_SetClimb_80066E88(x, y, z, obj->sizeX, obj->sizeY, 1);
        } else {
            Player_SetClimb_80066E88(x, y, z, obj->sizeX, obj->sizeY, 0);
        }
    }

    if (obj->model >= 0) {
        D_800B4E24_roomModels[obj->model].posX = x;
        D_800B4E24_roomModels[obj->model].posY = y;
        D_800B4E24_roomModels[obj->model].posZ = z;

        if ((*D_800B4E24_roomModels[obj->model].model & 0xF) == 3) {
            if (type == 8) {
                r.vx = (-node->unk6 / 100 << 12) / 360;
                r.vy = (-node->unk8 / 100 << 12) / 360;
                r.vz = (-node->unkA / 100 << 12) / 360;
                RotMatrixZYX(&r, (MATRIX *)D_800B4E24_roomModels[obj->model].rotOrMtx);
                cid = id;
                c = &D_800EC2A0_player;
                if (c->floorObj == cid) {
                    c->dir.vx = rcos(-r.vy);
                    c->dir.vz = rsin(-r.vy);
                    c->posX = D_800B4E24_roomModels[obj->model].posX;
                    c->posZ = D_800B4E24_roomModels[obj->model].posZ;
                }

                c2 = &D_800F5AE0_rcCar;
                if (c2->floorObj == cid) {
                    c2->dir.vx = rcos(-r.vy);
                    c2->dir.vz = rsin(-r.vy);
                    c2->posX = D_800B4E24_roomModels[obj->model].posX;
                    c2->posZ = D_800B4E24_roomModels[obj->model].posZ;
                }
            } else {
                r.vx = (node->unk6 << 12) / obj->unk2A;
                r.vy = (node->unk8 << 12) / obj->unk2C;
                r.vz = (node->unkA << 12) / obj->unk2E;
                Matrix_FromScale_800147F0(&r, (MATRIX *)D_800B4E24_roomModels[obj->model].rotOrMtx);

                if (D_800EC2A0_player.floorObj == id) {
                    D_800EC2A0_player.posY += obj->sizeY - node->unk8;
                    D_800EC2A0_player.posX = (D_800EC2A0_player.posX < (s16)obj->x) ? D_800EC2A0_player.posX + (obj->sizeX - node->unk6) : D_800EC2A0_player.posX - (obj->sizeX - node->unk6);
                    D_800EC2A0_player.posZ = (D_800EC2A0_player.posZ < obj->z) ? D_800EC2A0_player.posZ + (obj->sizeZ - node->unkA) : D_800EC2A0_player.posZ - (obj->sizeZ - node->unkA);
                }

                if (D_800F5AE0_rcCar.floorObj == id) {
                    D_800F5AE0_rcCar.posY += obj->sizeY - node->unk8;
                    D_800F5AE0_rcCar.posX = (D_800F5AE0_rcCar.posX < (s16)obj->x) ? D_800F5AE0_rcCar.posX + (obj->sizeX - node->unk6) : D_800F5AE0_rcCar.posX - (obj->sizeX - node->unk6);
                    D_800F5AE0_rcCar.posZ = (D_800F5AE0_rcCar.posZ < obj->z) ? D_800F5AE0_rcCar.posZ + (obj->sizeZ - node->unkA) : D_800F5AE0_rcCar.posZ - (obj->sizeZ - node->unkA);
                }
            }
        }
    }

    obj->x = x;
    obj->y = y;
    obj->z = z;

    if (type == 0xC) {
        obj->sizeX = node->unk6;
        obj->sizeY = node->unk8;
        obj->sizeZ = node->unkA;
    }

    obj->areaMask = RoomObj_AreaMask_80088ACC((RoomObj *)obj);
    {
        s16 nx = ((PathNode *)D_800EC410_game.pathNodes)[obj->unk22].next;
        obj->unk32++;
        obj->unk22 = nx;
    }

    if (node->duration <= 0) {
        obj->unk32 = 0;
    }

    return 0;
}

// D_800B3404_roomObjHandlers[9], the kind-9 area box: while Spike (or the RC car) is inside, moves him by (unk2A, unk2C, unk2E) * unk1C per frame; sub-kind 0x300 adds to his move vector instead (halved in stateFlags class 0x80; in room 0x1D it also calls func_8013FC18), 0x800 only calls the stage module's func_8013FC18, 0x100 moves him only in class 0xC0. The RC car is moved for every sub-kind except 0x300 and 0x800.
s32 RoomObjKind09_AreaPush_8008A590(RoomObj *a) {
    Player *p;
    RCCar *q;
    s16 dx, dy, dz;
    s16 kind;
    s16 off;

    dz = 0;
    dy = 0;
    dx = 0;
    kind = a->kind & 0xF00;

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
    if (p->posX >= a->x - a->sizeX && a->x + a->sizeX >= p->posX &&
        p->posZ >= a->z - a->sizeZ && a->z + a->sizeZ >= p->posZ &&
        p->posY + off >= a->y - a->sizeY && a->y >= p->posY + off) {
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
    }

    q = &D_800F5AE0_rcCar;
    if (q->active == 0) {
        return 0;
    }

    if (q->posX < a->x - a->sizeX || a->x + a->sizeX < q->posX ||
        q->posZ < a->z - a->sizeZ || a->z + a->sizeZ < q->posZ ||
        q->posY < a->y - a->sizeY || a->y < q->posY) {
        return 0;
    }

    if (kind != 0x300 && kind != 0x800) {
        q->posX += dx;
        q->posY += dy;
        q->posZ += dz;
    }

    return 0;
}

// D_800B3404_roomObjHandlers[10] room-object handler: carries riders by the move since last frame (x/y/z - baseX/Y/Z), copies the unk2A-2E facing to Spike while he stands on it, then syncs the model and base.
s32 RoomObjKind0A_External_8008A9FC(RoomObj *obj, s16 id) {
    Vec3s16 move;

    move.x = obj->x - obj->baseX;
    move.y = obj->y - obj->baseY;
    move.z = obj->z - obj->baseZ;
    RoomObj_MoveRiders_8008AB4C(obj, &move, id);

    if (D_800EC2F8_playerFloorObj == id) {
        if ((obj->unk2A != 0) || (obj->unk2C != 0) || (obj->unk2E != 0)) {
            D_800EC2A0_player.dir.vx = obj->unk2A;
            D_800EC2A0_player.dir.vy = obj->unk2C;
            D_800EC2A0_player.dir.vz = obj->unk2E;
        }
    }

    if (obj->model >= 0) {
        D_800B4E24_roomModels[obj->model].posX = obj->x;
        D_800B4E24_roomModels[obj->model].posY = obj->y;
        D_800B4E24_roomModels[obj->model].posZ = obj->z;
    }

    obj->baseX = obj->x;
    obj->baseY = obj->y;
    obj->baseZ = obj->z;
    obj->areaMask = RoomObj_AreaMask_80088ACC(obj);
    return 0;
}

// RoomObjKind0B_None_8008AB44 - verified byte-identical
// D_800B3404_roomObjHandlers[11] room-object handler: stub that returns 0.
int RoomObjKind0B_None_8008AB44(void) {
    return 0;
}

// ---- Riders and spin -----------------------------------------------------

s32 RoomObj_MoveRiders_8008AB4C(RoomObj *obj, Vec3s16 *delta, s16 id) {
    s16 x;

    x = delta->x;
    if (abs(x) > 0x200) {
        return 0;
    }

    if (abs(delta->y) > 0x400) {
        return 0;
    }

    if (abs(delta->z) > 0x200) {
        return 0;
    }

    if (D_800EC2A0_player.floorObj == id) {
        D_800EC2A0_player.posX += x;
        D_800EC2A0_player.posY += delta->y;
        D_800EC2A0_player.posZ += delta->z;
        Camera_MoveCurrent_800476B0(delta->x, delta->y, delta->z);
    }

    if (D_800F5AE0_rcCar.floorObj == id) {
        D_800F5AE0_rcCar.posX += delta->x;
        D_800F5AE0_rcCar.posY += delta->y;
        D_800F5AE0_rcCar.posZ += delta->z;
    }

    return 0;
}

s32 RoomObj_RotateRiders_8008AC90(RoomObj *obj, SVECTOR *center, s16 id) {
    SVECTOR rel;
    SVECTOR delta;
    SVECTOR prev;

    if ((obj->shape & 0xF000) != 0x3000) {
        return 0;
    }

    if (D_800EC2A0_player.floorObj == id) {
        rel.vx = D_800EC2A0_player.posX - center->vx;
        rel.vy = D_800EC2A0_player.posY - center->vy;
        rel.vz = D_800EC2A0_player.posZ - center->vz;
        prev.vx = D_800EC2A0_player.posX;
        prev.vy = D_800EC2A0_player.posY;
        prev.vz = D_800EC2A0_player.posZ;
        RoomObj_RotateRiderPos_8008ADF4(obj, center, &rel, &D_800EC2A0_player.posX);
        delta.vx = D_800EC2A0_player.posX - prev.vx;
        delta.vy = D_800EC2A0_player.posY - prev.vy;
        delta.vz = D_800EC2A0_player.posZ - prev.vz;
        Camera_MoveCurrent_800476B0(delta.vx, delta.vy, delta.vz);
    }

    if (D_800F5AE0_rcCar.floorObj != id) {
        return 0;
    }

    rel.vx = D_800F5AE0_rcCar.posX - center->vx;
    rel.vy = D_800F5AE0_rcCar.posY - center->vy;
    rel.vz = D_800F5AE0_rcCar.posZ - center->vz;
    RoomObj_RotateRiderPos_8008ADF4(obj, center, &rel, &D_800F5AE0_rcCar.posX);
    return 0;
}

s32 RoomObj_RotateRiderPos_8008ADF4(RoomObj *obj, SVECTOR *center, SVECTOR *rel, s32 *out) {
    s32 ang;
    s32 c;
    s32 s;
    s32 tmp;

    if (obj->unk2C != 0) {
        ang = RoomObj_SpinDelta_8008B078(obj->unk2C, obj->unk36);
        c = rcos(ang);
        s = rsin(ang);
        out[0] = center->vx + (((rel->vx * c) - (rel->vz * s)) / 4096);
        out[2] = center->vz + (((rel->vx * s) + (rel->vz * c)) / 4096);
    } else if (obj->unk2A != 0) {
        ang = RoomObj_SpinDelta_8008B078(obj->unk2A, obj->unk36);
        c = rcos(ang);
        s = rsin(ang);
        tmp = center->vz + (((rel->vz * c) - (rel->vy * s)) / 4096);
        out[2] = tmp;

        if (tmp == center->vz + rel->vz) {
            if (rel->vz > 0) {
                out[2] = tmp + 1;
            } else {
                out[2] = tmp - 1;
            }
        }

        out[1] = center->vy + (((rel->vz * s) + (rel->vy * c)) / 4096);
    } else if (obj->unk2E != 0) {
        ang = RoomObj_SpinDelta_8008B078(obj->unk2E, obj->unk36);
        c = rcos(ang);
        s = rsin(ang);
        tmp = center->vx + (((rel->vx * c) - (rel->vy * s)) / 4096);
        out[0] = tmp;

        if (tmp == center->vx + rel->vx) {
            if (rel->vx > 0) {
                out[0] = tmp + 1;
            } else {
                out[0] = tmp - 1;
            }
        }

        out[1] = center->vy + (((rel->vx * s) + (rel->vy * c)) / 4096);
    }

    return 0;
}

// Angle step (0x1000 units) between spin phase `phase` and the previous phase (phase-1, or phase+1 when rate < 0) for spin rate `rate`; used by RoomObj_RotateRiderPos.
s32 RoomObj_SpinDelta_8008B078(s16 rate, s16 phase) {
    s32 prev;
    s32 cur;

    cur = (phase << 12) / rate;

    if (rate > 0) {
        prev = phase - 1;
        if (prev < 0) {
            prev += rate;
        }
    } else if (rate < 0) {
        prev = phase + 1;
        if (prev > rate) {
            prev -= rate;
        }
    }

    prev = (prev << 12) / rate;

    if (rate < 0) {
        prev = -prev;
        cur = -cur;
    }

    return cur - prev;
}

s32 RoomObj_SpinModel_8008B140(RoomObj *a) {
    SVECTOR v;
    RoomModel *n;

    n = D_800B4E24_roomModels;
    if ((*n[a->model].model & 0xF) != 3) {
        return -1;
    }

    if ((a->shape & 0xF000) == 0x3000) {
        if (a->unk2C != 0) {
            v.vy = (a->unk36 << 12) / a->unk2C;

            if (a->unk2C > 0) {
                v.vy = -v.vy;
            }

            v.vx = 0;
            v.vz = 0;
        } else if (a->unk2A != 0) {
            v.vx = (a->unk36 << 12) / a->unk2A;

            if (a->unk2A > 0) {
                v.vx = -v.vx;
            }

            v.vy = 0;
            v.vz = 0;
        } else if (a->unk2E != 0) {
            v.vz = (a->unk36 << 12) / a->unk2E;

            if (a->unk2E < 0) {
                v.vz = -v.vz;
            }

            v.vx = 0;
            v.vy = 0;
        } else {
            return 0;
        }

        RotMatrixZYX(&v, (MATRIX *)n[a->model].rotOrMtx);
        return 1;
    }

    return 0;
}

s32 RoomObj_StepSpin_8008B308(RoomObj *obj) {
    if ((obj->shape & 0xF000) != 0x3000) {
        return 0;
    }

    if (obj->unk2C != 0) {
        if (obj->unk2C > 0) {
            obj->unk36++;
            if (obj->unk36 > obj->unk2C) {
                obj->unk36 -= obj->unk2C;
            }
        } else if (obj->unk2C < 0) {
            obj->unk36--;
            if (obj->unk36 < obj->unk2C) {
                obj->unk36 -= obj->unk2C;
            }
        }
    } else if (obj->unk2A != 0) {
        if (obj->unk2A > 0) {
            obj->unk36++;
            if (obj->unk36 > obj->unk2A) {
                obj->unk36 -= obj->unk2A;
            }
        } else if (obj->unk2A < 0) {
            obj->unk36--;
            if (obj->unk36 < obj->unk2A) {
                obj->unk36 -= obj->unk2A;
            }
        }
    } else if (obj->unk2E != 0) {
        if (obj->unk2E > 0) {
            obj->unk36++;
            if (obj->unk36 > obj->unk2E) {
                obj->unk36 -= obj->unk2E;
            }
        } else if (obj->unk2E < 0) {
            obj->unk36--;
            if (obj->unk36 < obj->unk2E) {
                obj->unk36 -= obj->unk2E;
            }
        }
    }

    return 0;
}

// ---- Ground probes and links ---------------------------------------------

s32 RoomObj_ProbeGround_8008B484(RoomObj *box, s16 offX, s16 offZ, u16 *outY) {
    GroundHitU *hw;
    s16 *scr;
    s16 dx;
    s16 dz;
    s16 t;
    s16 va2;
    s16 va1;
    s16 va0;
    u16 tmp;

    hw = (GroundHitU *)0x1F8003F0;
    scr = (s16 *)0x1F80003C;

    dx = box->sizeX - 2;
    dz = box->sizeZ - 2;
    D_800EC410_game.queryMode = 1;

    t = Ground_GetHeight_80043420(box->x + offX - dx, box->y, box->z + offZ + dz);
    scr[0] = t;

    if (t < box->y) {
        *outY = box->y;
        return 1;
    }

    if ((s16)hw->unk8 == 1 && hw->unk0 < 0) {
        scr[0] = 0x7FFF;
    }

    D_800EC410_game.queryMode = 1;
    t = Ground_GetHeight_80043420(box->x + offX + dx, box->y, box->z + offZ + dz);
    scr[1] = t;

    if (t < box->y) {
        *outY = box->y;
        return 1;
    }

    if ((s16)hw->unk8 == 1 && hw->unk0 < 0) {
        scr[1] = 0x7FFF;
    }

    D_800EC410_game.queryMode = 1;
    t = Ground_GetHeight_80043420(box->x + offX - dx, box->y, box->z + offZ - dz);
    scr[2] = t;

    if (t < box->y) {
        *outY = box->y;
        return 1;
    }

    if ((s16)hw->unk8 == 1 && hw->unk0 < 0) {
        scr[2] = 0x7FFF;
    }

    D_800EC410_game.queryMode = 1;
    t = Ground_GetHeight_80043420(box->x + offX + dx, box->y, box->z + offZ - dz);
    scr[3] = t;

    if (t < box->y) {
        *outY = box->y;
        return 1;
    }

    if ((s16)hw->unk8 == 1 && hw->unk0 < 0) {
        scr[3] = 0x7FFF;
    }

    D_800EC410_game.queryMode = 1;
    scr[4] = Ground_GetHeight_80043420(box->x + offX, box->y, box->z + offZ);
    if (scr[3] < box->y) {
        *outY = box->y;
        return 1;
    }

    if ((s16)hw->unk8 == 1 && hw->unk0 < 0) {
        scr[4] = 0x7FFF;
    }

    va2 = scr[1];

    if (scr[0] < scr[1]) {
        va2 = scr[0];
    }

    tmp = scr[3];

    if (scr[3] > scr[2]) {
        tmp = scr[2];
    }

    va1 = tmp;
    if (va2 < va1) {
        va1 = va2;
    }

    va0 = scr[4];

    if (va1 < scr[4]) {
        va0 = va1;
    }

    *outY = va0;
    return 0;
}

s32 RoomObj_RunLinks_8008B8D8(RoomObj *obj, s16 id) {
    s16 idx;
    s32 dist;
    LinkNode *node;

    idx = obj->link;
    if (idx < 0) {
        return 0;
    }

    {
        dist = Vec_Length_80046638(D_800EC2A0_player.posX - obj->x, D_800EC2A0_player.posY - obj->y, D_800EC2A0_player.posZ - obj->z);
        obj->flags &= ~0x100;
        do {
            node = &D_800F4410_gameHi.links[idx];
            switch (node->type) {
            case 0:
            case 1:
            case 2:
            case 4:
            case 6:
            case 7:
                break;
            case 3:
                RoomObj_LinkTrigger_8008BA60(obj, (LinkNodeS *)node, dist, id);
                break;
            case 5:
                if (node->letter == 0x50 && node->unk4 >= 0 && node->unk6 >= 0) {
                    if ((D_800F4410_gameHi.roomObjs[node->unk4].flags & 0xF) == 1) {
                        D_800F4410_gameHi.pathNodes[node->unk6].next = node->unk8;
                    } else {
                        D_800F4410_gameHi.pathNodes[node->unk6].next = node->unkA;
                    }
                }
                break;
            }

            idx = node->next;
        } while (idx >= 0);
    }

    return 0;
}

s32 RoomObj_LinkTrigger_8008BA60(RoomObj *a, LinkNodeS *n, s32 dist, s16 id) {
    s16 type;
    s16 kind;
    s32 lo;
    u16 st;
    RoomObj *t;
    s16 c;
    s16 m;
    s32 h;
    s16 v;

    type = a->kind & 0xFF;
    kind = a->kind & 0xF00;

    switch (n->letter) {
    case 'A':
        break;
    case 'M':
        if (D_800EC2A0_player.floorObj == id) {
            u16 st = a->flags;
            if ((st & 0xF) == 1 && (D_800EC2A0_player.stateFlags & 0xF0) != 0x60) {
                a->flags = (st & 0x8000) | 2;

                if (type == 0) {
                    a->unk1C = 0x20;
                    a->unk32 = n->unk4;
                    a->unk34 = st & 0xF;
                }
                break;
            }
            else if ((a->flags & 0xF) == 2 && a->unk34 == 0 && type == 0) {
                a->flags = (a->flags & 0x8000) | 1;
                a->unk1C = 0;
                a->unk34 = 0;
            }
            break;
        }

        lo = a->flags & 0xF;
        if (lo == 2 && (type == 2 || type == 8 || type == 0xC) && a->unk32 == 0) {
            a->flags = (a->flags & 0x8000) | 1;
        }
        break;
    case 'T':
        if (n->unk4 >= 0) {
            dist = Vec_Length_80046638(D_800EC410_game.roomObjs[n->unk4].x - a->x, D_800EC410_game.roomObjs[n->unk4].y - a->y, D_800EC410_game.roomObjs[n->unk4].z - a->z);
        }

        if (dist < n->unk6) {
            u16 st = a->flags;
            lo = st & 0xF;
            if (lo != 1) {
                break;
            }

            a->flags = (st & 0x8000) | 2;

            if (type == 0) {
                a->unk1C = 0x20;
                a->unk32 = 0;
                a->unk34 = lo;
            }

            a->flags |= 0x100;
            break;
        }

        lo = a->flags & 0x10F;
        if (lo == 2 && (type == 2 || type == 8 || type == 0xC) && a->unk32 == 0) {
            a->flags = (a->flags & 0x8000) | 1;
        }
        break;
    case 'C':
        if (n->unk4 < dist) {
            RoomObj_ResetToBase_8008BE94(a);
        }
        break;
    case 'S':
        st = a->flags;
        if ((st & 0xF) != 1) {
            break;
        }

        if ((D_800EC410_game.roomObjs[n->unk4].flags & 0xF) != 2) {
            break;
        }

        a->flags = (st & 0x8000) | 2;

        if (type != 0) {
            break;
        }

        a->unk1C = 0x20;
        a->unk32 = n->unk6;
        a->unk34 = st & 0xF;
        break;
    case 'Z':
        if ((a->flags & 0xF) != 2) {
            break;
        }

        if (n->unk6 == 0 || (a->kind & 0xF00) == 0x600) {
            a->unk1C = n->unk4;
            break;
        }

        c = ++a->unk32;
        if (a->unk34 == 0) {
            if (c > n->unkA) {
                a->unk32 = 0;
                a->unk34 = 1;
            }

        zero:
            a->unk1C = 0;
            break;
        } else {
            if (c > (m = n->unk8)) {
                a->unk32 = 0;
                a->unk34 = 0;
                // shares the unk1C = 0 tail above; written out here it lands in this branch instead; needed for the byte match
                goto zero;
            } else {
                if (kind == 0x300) {
                    h = m / 2;
                    if (c < h) {
                        a->unk1C = n->unk4 * c / h;
                        break;
                    }

                    v = n->unk4 - n->unk4 * (c - h) / h;
                } else {
                    v = n->unk4;
                }

                a->unk1C = v;
                break;
            }
        }
        break;
    }

    return 0;
}

s32 RoomObj_ResetToBase_8008BE94(RoomObj *obj) {
    s32 idx;

    obj->flags = (obj->flags & 0x8000) | 1;
    obj->x = obj->baseX;
    obj->y = obj->baseY;
    obj->z = obj->baseZ;
    idx = obj->model;
    if (idx >= 0) {
        D_800B4E24_roomModels[idx].posX = obj->x;
        D_800B4E24_roomModels[obj->model].posY = obj->y;
        D_800B4E24_roomModels[obj->model].posZ = obj->z;
        D_800B4E24_roomModels[obj->model].areaMask = 0xFFFF;
    }

    obj->unk32 = 0;
    obj->phase = 0;
    return 0;
}

s32 RoomObj_ProbePoint_8008BF2C(RoomObj *obj, SVECTOR *out) {
    out->vx = obj->x;
    out->vy = obj->y;
    out->vz = obj->z;

    if ((obj->shape & 0xF000) != 0x4000) {
        return 0;
    }

    switch (obj->shape & 0xF00) {
    case 0x000:
        out->vx += obj->sizeX / 2;
        out->vz += obj->sizeZ / 2;
        break;
    case 0x400:
        out->vx += obj->sizeX / 2;
        out->vz -= obj->sizeZ / 2;
        break;
    case 0x800:
        out->vx -= obj->sizeX / 2;
        out->vz -= obj->sizeZ / 2;
        break;
    case 0xC00:
        out->vx -= obj->sizeX / 2;
        out->vz += obj->sizeZ / 2;
        break;
    }

    return 0;
}
