#include "ctx.h"
#include "game.h"
#include "roommodel.h"

typedef struct Thing {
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
} Thing;

extern Game D_800EC410_game;
typedef struct { u8 pad[0x214]; Thing *roomObjs; u8 pad8218[0x28C - 0x218]; s16 roomObjCount; } Hi; // Game.roomObjCount (game.h:185)
extern RoomModel *D_800B4E24_roomModels;
extern s32 D_800B3444_kind13Obj;
extern s32 D_800B3448_pushBlockSeTimer;

extern s16 RoomObj_AreaMask_80088ACC(Thing *);
extern void Matrix_FromScale_800147F0(SVECTOR *, s32);
extern void func_8013FC00(s32);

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
        Hi *g = (Hi *)(b + o8);
        if (g->roomObjs[i].flags & 0x8000) {
            res = 0;
        } else if (g->roomObjs[i].kind != 0 && g->roomObjs[i].kind != 9) {
            res = 0x1111;
        } else {
            res = RoomObj_AreaMask_80088ACC(&g->roomObjs[i]);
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
                { Thing *t = g->roomObjs;
                v.vx = 0;
                v.vy = 0;
                v.vz = 0;
                Matrix_FromScale_800147F0(&v, D_800B4E24_roomModels[t[i].model].rotOrMtx); }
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
