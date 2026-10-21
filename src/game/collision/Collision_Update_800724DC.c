#include "ctx.h"
#include "collision.h"
#include "roomgrid.h"
#include "player.h"
#include "game.h"
#include "roomobj.h"

typedef struct {
    u8 pad0[0x100];
    s32 freezeFlags;                    // Game.freezeFlags (0x8100)
    u8 pad104[0x158 - 0x104];
    u16 playerMode;                     // Game.playerMode (0x8158)
} Unk800F4410;

extern Player D_800EC2A0_player;
extern Game D_800EC410_game;
extern CollisionNode *D_800B21B8_collisionHead;
extern s16 D_800B21A4_collisionObjTests;
extern s16 D_800B21A8_segmentObj;
extern s16 D_800B21AA_climbObj;
extern s16 D_800B21AC_collisionKind;
extern CollisionShape *D_800B2198_collisionPrev;
extern Unk800F4410 D_800F4410_gameHi;
extern s16 D_800EC388_playerCookies;
extern s32 D_800B2210_groundQueryCount;

extern void Collision_MemoClearSeen_800724B4(void);
extern void Collision_FreeShape_80072334(CollisionShape *);
extern s32 Collision_Remove_80072078(CollisionShape *);
extern s32 Collision_GatherNearby_800730AC(s16, CollisionShape *);
extern void Tank_EngineSound_80072C48(CollisionShape *);
extern void RCCar_EngineSound_80072A74(CollisionShape *);
extern void Collision_ClampFallToGround_80072D88(CollisionShape *);
extern void Collision_ReturnZero_80072E24(CollisionShape *);
extern s32 Collision_PushOut_800734B0(s16, CollisionShape *);
extern void Collision_MoveVertical_80072E2C(CollisionShape *, s16, s32);
extern void Player_TryLedgeGrab_80063F24(void);
extern void Collision_FindObjUnder_80079328(CollisionShape *, s32);
extern void Collision_PushBodies_8007780C(CollisionNode *);
extern void Collision_UpdateAttack_800780E8(s16, CollisionNode *);
extern void Item_CheckPickup_80078918(s16, CollisionNode *);
extern void Collision_RingVsPlayer_80077D78(s16, CollisionNode *);
extern void Collision_SphereVsBodies_80077F48(s16, CollisionNode *);
extern void Collision_MemoAge_80072448(void);

s32 Collision_Update_800724DC(void) {
    CollisionNode *n;
    CollisionNode *next;
    CollisionShape *o;
    Game *g;
    s32 i;
    s32 t;

    if (D_800EC2A0_player.state == 0x2D) {
        D_800EC2A0_player.posX += D_800EC2A0_player.moveX;
        D_800EC2A0_player.posY += D_800EC2A0_player.moveY;
        D_800EC2A0_player.posZ += D_800EC2A0_player.moveZ;
        return 0;
    }

    n = D_800B21B8_collisionHead;
    D_800B21A4_collisionObjTests = 0;
    g = &D_800EC410_game;
    g->floorIgnoreObj = -1;

    for (i = g->roomObjCount - 1; i >= 0; i--) {
        g->roomObjs[i].contact = -1;
    }

    Collision_MemoClearSeen_800724B4();

    for (; n != 0; n = next) {
        o = n->shape;
        t = n->type;
        next = n->next;

        switch (t) {
        case 6:
        case 7:
        case 8:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
        case 17:
            if (o->life == 0) {
                Collision_FreeShape_80072334(o);
                Collision_Remove_80072078(o);
            }
            break;
        }

        o->contact = 0;
    }

    for (n = D_800B21B8_collisionHead; n != 0; n = next) {
        D_800B21AC_collisionKind = n->type;
        o = n->shape;
        next = n->next;

        switch (n->type) {
        case 1:
            *D_800B2198_collisionPrev = *o;
            D_800B21A8_segmentObj = D_800B21AA_climbObj = -1;

            if (D_800F4410_gameHi.playerMode == 2) {
                Collision_GatherNearby_800730AC(1, o);
                break;
            }

            if (D_800F4410_gameHi.playerMode == 6) {
                D_800B21A8_segmentObj = o->floorObj;
            } else if (D_800F4410_gameHi.playerMode == 5) {
                D_800B21AA_climbObj = o->floorObj;
                o->moveZ = 0;
                o->moveX = 0;
            }

            o->floorObj = -1;
            Tank_EngineSound_80072C48(o);
            Collision_ClampFallToGround_80072D88(o);
            Collision_ReturnZero_80072E24(o);
            Collision_GatherNearby_800730AC(1, o);
            Collision_MoveVertical_80072E2C(o, n->type, Collision_PushOut_800734B0(n->type, o));
            Player_TryLedgeGrab_80063F24();
            Collision_FindObjUnder_80079328(o, 1);
            break;
        case 2:
            *D_800B2198_collisionPrev = *o;
            o->floorObj = -1;
            RCCar_EngineSound_80072A74(o);
            Collision_ClampFallToGround_80072D88(o);
            Collision_ReturnZero_80072E24(o);
            Collision_GatherNearby_800730AC(2, o);
            Collision_MoveVertical_80072E2C(o, n->type, Collision_PushOut_800734B0(n->type, o));
            Collision_FindObjUnder_80079328(o, 2);
            break;
        case 3:
        case 4:
        case 5:
            Collision_PushBodies_8007780C(n);
            break;
        case 6:
        case 7:
        case 12:
        case 13:
            Collision_GatherNearby_800730AC(n->type, o);
        case 8:
        case 14:
        case 15:
            Collision_UpdateAttack_800780E8(n->type, n);
            o->life--;
            break;
        case 9:
            if (D_800F4410_gameHi.freezeFlags == 0 && D_800EC388_playerCookies > 0) {
                Item_CheckPickup_80078918(n->type, n);
            }
            break;
        case 10:
        case 11:
            break;
        case 16:
            Collision_RingVsPlayer_80077D78(n->type, n);
            o->life--;
            break;
        case 17:
            Collision_SphereVsBodies_80077F48(n->type, n);
            o->life--;
            break;
        }

        o->x = o->x < -(((s16)D_800EC060_roomGrid.w - 1) << 8) ? -(((s16)D_800EC060_roomGrid.w - 1) << 8) : (o->x > (((s16)D_800EC060_roomGrid.w - 1) << 8) ? (((s16)D_800EC060_roomGrid.w - 1) << 8) : o->x);
        o->z = o->z < -(((s16)D_800EC060_roomGrid.d - 1) << 8) ? -(((s16)D_800EC060_roomGrid.d - 1) << 8) : (o->z > (((s16)D_800EC060_roomGrid.d - 1) << 8) ? (((s16)D_800EC060_roomGrid.d - 1) << 8) : o->z);
    }

    Collision_MemoAge_80072448();
    D_800B2210_groundQueryCount = 0;
    return 0;
}
