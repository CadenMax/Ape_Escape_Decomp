#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Struct90ADC {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 turnMax;                        // cap of count (box sizeY * 2)
    s16 unk8[5]; // 0x08
    s16 unk12; // 0x12
    s16 rate;                           // turn added to count each frame
    s16 turn;                           // 0x16 Mechanism.unk16 slot (other entries read it as count); here the accumulated turn, capped at turnMax
} Struct90ADC;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

extern void RotMatrixZYX(SVECTOR *, MATRIX *);

// Mechanism update paired with Mechanism_TouchTurnerInit_80090A88: while the box is touched (contact >= 0) raises the rate by 0x60 (max 0xB4), else lets it fall back; accumulates it into turn (+0x16, capped at turnMax; readers include Mechanism_CountRiseUpdate_8008F61C (seen in room 0x15) and the Frozen Ocean and Specter's factory Mechanism_CountMoveUpdate (seen in rooms 0x1D, 0x3B, 0x3C), all in the running game) and turns up to four models unk8[1..4], 0x100 apart, about x or z by sub-type 0x37-0x3A.
// It builds turn speed only while something touches its box; when released it keeps turning briefly, then winds
// turn back to 0. Was TouchWheel. In game (room 0x2A, in-game check 2026-10-08) what moves as turn rises is a tall
// wooden structure that tips from upright to flat; the round spoked object beside it does not move. A help letter speaks
// of a "round handle that looks like a big cogwheel" turned with the Stun Club and the right stick (PAL .bin 0x2BF6EC /
// 0x2BF71D); it is room 0x2A's letter, message 72 (seen in PCSX-Redux, in-game tests round 14). Room 0x2A's entry turns models 0x2E-0x31 (46-49 in
// the in-game run). Room 0x08's two (sub-types 0x37 / 0x3A) beside its "strange device ... Use the Stun Club to hit" letter (message 41, PAL .bin 0x2ADA08) are the room data's (entry 0: object 47, models 66-69; entry 1: object 48, models 62-65), updated every frame; touching object 47 turns only its own device (seen in PCSX-Redux, in-game tests round 14).
s32 Mechanism_TouchTurnerUpdate_80090ADC(Struct90ADC *e) {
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
