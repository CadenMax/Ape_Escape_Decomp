#include "ctx.h"
#include "player.h"
#include "game.h"
#include "roomobj.h"

typedef struct Body {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    u8 pad18[0x1E - 0x18];
    s16 unk1E;
    u8 pad20[0x2A - 0x20];
    u16 unk2A;
    s32 unk2C;
    u8 pad30[0x34 - 0x30];
    s16 unk34;
    u8 pad36[2];
} Body;

typedef struct Node {
    s16 unk0;
    s16 unk2;
    Body *unk4;
    s32 unk8;
    struct Node *unkC;
    struct Node *unk10;
} Node;

typedef struct {
    u8 pad0[0x100];
    s32 unk100;
    u8 pad104[0x158 - 0x104];
    u16 unk158;
} Unk800F4410;

typedef struct {
    s16 x;
    s16 y;
} Lim;

extern Player D_800EC2A0_player;
extern Game D_800EC410_game;
extern Node *D_800B21B8_collisionHead;
extern s16 D_800B21A4_collisionHitCount;
extern s16 D_800B21A8_segmentObj;
extern s16 D_800B21AA_climbObj;
extern s16 D_800B21AC_collisionKind;
extern Body *D_800B2198_collisionPrev;
extern Unk800F4410 D_800F4410_gameHi;
extern Lim D_800EC060_roomGrid;
extern s16 D_800EC388_playerCookies;
extern s32 D_800B2210_groundQueryCount;

extern void Collision_MemoClearSeen_800724B4(void);
extern void Collision_FreeShape_80072334(Body *);
extern s32 Collision_Remove_80072078(Body *);
extern s32 Collision_GatherNearby_800730AC(s16, Body *);
extern void Tank_EngineSound_80072C48(Body *);
extern void RCCar_EngineSound_80072A74(Body *);
extern void Collision_ClampFallToGround_80072D88(Body *);
extern void func_80072E24(Body *);
extern s32 Collision_PushOut_800734B0(s16, Body *);
extern void Collision_MoveVertical_80072E2C(Body *, s16, s32);
extern void Player_TryLedgeGrab_80063F24(void);
extern void Collision_FindObjUnder_80079328(Body *, s32);
extern void Collision_PushBodies_8007780C(Node *);
extern void Collision_UpdateAttack_800780E8(s16, Node *);
extern void Item_CheckPickup_80078918(s16, Node *);
extern void Collision_RingVsPlayer_80077D78(s16, Node *);
extern void Collision_SphereVsBodies_80077F48(s16, Node *);
extern void Collision_MemoAge_80072448(void);

s32 Collision_Update_800724DC(void) {
    Node *n;
    Node *next;
    Body *o;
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
    D_800B21A4_collisionHitCount = 0;
    g = &D_800EC410_game;
    g->floorIgnoreObj = -1;
    for (i = g->roomObjCount - 1; i >= 0; i--) {
        g->roomObjs[i].contact = -1;
    }
    Collision_MemoClearSeen_800724B4();
    for (; n != 0; n = next) {
        o = n->unk4;
        t = n->unk0;
        next = n->unkC;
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
            if (o->unk2A == 0) {
                Collision_FreeShape_80072334(o);
                Collision_Remove_80072078(o);
            }
            break;
        }
        o->unk2C = 0;
    }
    for (n = D_800B21B8_collisionHead; n != 0; n = next) {
        D_800B21AC_collisionKind = n->unk0;
        o = n->unk4;
        next = n->unkC;
        switch (n->unk0) {
        case 1:
            *D_800B2198_collisionPrev = *o;
            D_800B21A8_segmentObj = D_800B21AA_climbObj = -1;
            if (D_800F4410_gameHi.unk158 == 2) {
                Collision_GatherNearby_800730AC(1, o);
                break;
            }
            if (D_800F4410_gameHi.unk158 == 6) {
                D_800B21A8_segmentObj = o->unk34;
            } else if (D_800F4410_gameHi.unk158 == 5) {
                D_800B21AA_climbObj = o->unk34;
                o->unk14 = 0;
                o->unkC = 0;
            }
            o->unk34 = -1;
            Tank_EngineSound_80072C48(o);
            Collision_ClampFallToGround_80072D88(o);
            func_80072E24(o);
            Collision_GatherNearby_800730AC(1, o);
            Collision_MoveVertical_80072E2C(o, n->unk0, Collision_PushOut_800734B0(n->unk0, o));
            Player_TryLedgeGrab_80063F24();
            Collision_FindObjUnder_80079328(o, 1);
            break;
        case 2:
            *D_800B2198_collisionPrev = *o;
            o->unk34 = -1;
            RCCar_EngineSound_80072A74(o);
            Collision_ClampFallToGround_80072D88(o);
            func_80072E24(o);
            Collision_GatherNearby_800730AC(2, o);
            Collision_MoveVertical_80072E2C(o, n->unk0, Collision_PushOut_800734B0(n->unk0, o));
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
            Collision_GatherNearby_800730AC(n->unk0, o);
        case 8:
        case 14:
        case 15:
            Collision_UpdateAttack_800780E8(n->unk0, n);
            o->unk2A--;
            break;
        case 9:
            if (D_800F4410_gameHi.unk100 == 0 && D_800EC388_playerCookies > 0) {
                Item_CheckPickup_80078918(n->unk0, n);
            }
            break;
        case 10:
        case 11:
            break;
        case 16:
            Collision_RingVsPlayer_80077D78(n->unk0, n);
            o->unk2A--;
            break;
        case 17:
            Collision_SphereVsBodies_80077F48(n->unk0, n);
            o->unk2A--;
            break;
        }
        o->unk0 = o->unk0 < -((D_800EC060_roomGrid.x - 1) << 8) ? -((D_800EC060_roomGrid.x - 1) << 8) : (o->unk0 > ((D_800EC060_roomGrid.x - 1) << 8) ? ((D_800EC060_roomGrid.x - 1) << 8) : o->unk0);
        o->unk8 = o->unk8 < -((D_800EC060_roomGrid.y - 1) << 8) ? -((D_800EC060_roomGrid.y - 1) << 8) : (o->unk8 > ((D_800EC060_roomGrid.y - 1) << 8) ? ((D_800EC060_roomGrid.y - 1) << 8) : o->unk8);
    }
    Collision_MemoAge_80072448();
    D_800B2210_groundQueryCount = 0;
    return 0;
}
