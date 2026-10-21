#include "ctx.h"
#include "player.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Ctrl {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 unk6;                           // two uses: state 1 frame counter up to delayFrames, state 2 fall speed (+fallAccel per frame)
    s16 delayFrames;                    // frames between being stood on and the drop
    s16 fallAccel;                      // added to the fall speed (unk6) per frame
    s16 fallDepth;                      // how far it drops below baseY
    s16 resetDist;                      // the floor re-arms (state 0) once the player is farther than this from it (SquareRoot0 of the squared 3D distance)
    s16 unk10;                          // nonzero = when the drop starts it spawns Effect_Spawn 0x100, Effect_SpawnWaterGlow, D_800B1E04_waterRing rings and SE 0x72, and the floor stays at baseY + fallDepth until it resets (y back to baseY); zero = past fallDepth it vanishes (flags 0x8000, model areaMask 0, y back to baseY) and reappears on reset
    s16 unk12;
    s16 fallOffset;                     // current drop below baseY (the Mechanism unk14 slot)
} Ctrl;

extern Game D_800EC410_game;
extern s16 D_800EC2F8_playerFloorObj;
extern Player D_800EC2A0_player;
extern RoomModel *D_800B4E24_roomModels;
extern void Sound_PlaySEAt_80087AF8(s32, RoomObj *);
extern s32 SquareRoot0(s32);

extern s32 Mechanism_FallingFloorMonkeyOn_80141034(RoomObj *);
extern void Effect_Spawn_80069918(s32, RoomObj *);
extern void Effect_SpawnWaterGlow_8006EF68(RoomObj *);
extern void Effect_SpawnRings_800702E4(RoomObj *, void *, s32, s32, s32);
extern void Sound_PlaySE_800878D0(s32);
extern u8 D_800B1E04_waterRing[];

static inline void set_y(RoomObj *o, s16 y) {
    o->y = y;

    if (o->model >= 0) {
        D_800B4E24_roomModels[o->model].posY = y;
    }
}

s32 Mechanism_FallingFloorUpdate_80140D4C(Ctrl *ctrl) {
    RoomObj *o = &D_800EC410_game.roomObjs[ctrl->roomObj];
    s32 dx, dy, dz;
    s32 d;
    s16 v;

    switch (ctrl->state) {
    case 0:
        d = Mechanism_FallingFloorMonkeyOn_80141034(o);
        if (D_800EC2F8_playerFloorObj == ctrl->roomObj || d != 0) {
            ctrl->state = 1;
            ctrl->unk6 = 0;
        }
        break;
    case 1:
        ctrl->unk6++;
        if (ctrl->delayFrames < ctrl->unk6) {
            ctrl->state = 2;
            ctrl->unk6 = 0;
            ctrl->fallOffset = 0;

            if (ctrl->unk10 != 0) {
                Effect_Spawn_80069918(0x100, o);
                Effect_SpawnWaterGlow_8006EF68(o);
                Effect_SpawnRings_800702E4(o, D_800B1E04_waterRing, 1, 0, 0);
                Sound_PlaySE_800878D0(0x72);
            }
        }
        break;
    case 2:
        ctrl->unk6 += ctrl->fallAccel;
        ctrl->fallOffset += ctrl->unk6;
        if (ctrl->fallDepth < ctrl->fallOffset) {
            ctrl->state = 3;
            ctrl->unk6 = 0;

            if (ctrl->unk10 == 0) {
                o->flags |= 0x8000;
                v = o->baseY;
                o->y = v;

                if (o->model >= 0) {
                    D_800B4E24_roomModels[o->model].posY = v;
                    D_800B4E24_roomModels[o->model].areaMask = 0;
                }
            } else {
                set_y(o, o->baseY + ctrl->fallDepth);
            }
        } else {
            set_y(o, o->baseY + ctrl->fallOffset);
        }
        break;
    case 3:
        dx = D_800EC2A0_player.posX - o->x;
        dy = D_800EC2A0_player.posY - o->y;
        dz = D_800EC2A0_player.posZ - o->z;
        d = SquareRoot0(dx * dx + dy * dy + dz * dz);
        if (ctrl->resetDist < d) {
            ctrl->state = 0;
            ctrl->unk6 = 0;

            if (ctrl->unk10 == 0) {
                o->flags &= 0x7FFF;

                if (o->model >= 0) {
                    D_800B4E24_roomModels[o->model].areaMask = 0xFFFF;
                }
            } else {
                set_y(o, o->baseY);
            }
        }
        break;
    }

    return 0;
}
