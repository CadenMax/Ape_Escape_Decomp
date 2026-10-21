#include "ctx.h"
#include "roomgrid.h"
#include "game.h"
#include "gadget.h"

typedef Bytes4 Word4;

typedef struct {
    u8 b[8];
} Word8;

typedef union {
    u32 w;
    u8 b;
} Ent;

typedef struct {
    s32 flags;                          // bit 0: RoomGrid_Draw returns at once; bit 1: no ground grid (Room_SetupModels and Ground_GetHeight skip it); bit 2: passed into RoomModel_Draw's emit flags by RoomModels_Draw
    s32 roomMapOfs;                     // word offset of the room map
    s32 modelTableOfs;                  // word offset of the model table
    s32 modelPlacementsOfs;             // word offset of the model count word, placements follow
    s32 offsetTableOfs;                 // word offset of a table of 5 byte offsets: floor grid, floor nodes, room objects, path nodes, links (Room_Enter)
    u8 pad14[0xC];
    RoomColour fogColour;               // fog colour, copied to D_800EC060_roomGrid.fogColour
    u8 fadeR;                           // fade texture target colour r
    u8 fadeG;                           // fade texture target colour g
    u8 fadeB;                           // fade texture target colour b
    u8 unk27;
    u16 fogOn;                          // non-zero: fogStart = fogNear and fogScale = 0x1000000 / (fogFar - fogNear) (Room_Enter then overwrites the scale with 0xF000); 0: fogStart 0x4B0
    u16 fadeTex;                        // non-zero = build the fade textures
    u16 fogNear;                        // fog start depth
    u16 fogFar;                         // fog end depth
    u8 pad30[4];
    Ent sections[8];                    // 8 section words: low byte type, >> 8 word offset
} LvlHdr;


extern s32 D_800A8B34_demoInputIdx;
extern s32 D_800A8B38_demoPlaying;
extern s16 D_800AE9D0_rand1;
extern u16 D_800AE9D2_rand2;
extern Game D_800EC410_game;
extern s32 D_800E39A4_cdLoadEnd;
extern s32 D_800F4E90_hudPanelFlags[];
extern MATRIX D_800E9D20_boneMats[];
extern MATRIX D_800F47F0_poseMats[];
extern MATRIX D_800E7980_viewMatrix;
extern MATRIX D_800EC3F0_cameraRot;
extern Gadgets D_800F51E0_gadgets;
extern s32 D_80154240_stageTriggerZoneCount;
extern s32 D_80154000_loadBuf;
extern Word4 D_800AE9F4_monColorByRoom[];
extern Word8 D_800A48D0_fadeTexSrcRect;

extern void Mem_Init_8008C0FC(void);
extern void Mem_SetBumpPtr_8008C138(s32);
extern s32 Room_Kind_80010CA4(s32);
extern s32 Room_Stage_80010CC0(s32);
extern void Matrix_Identity_8004639C(MATRIX *);
extern void Vehicle_ClearFlags_8007B018(void);
extern void Vram_MoveList_80069148(void *);
extern void Room_SetAreaBoxes_800433A0(void *);
extern void MessageObj_ClearAll_80071600(void);
extern void Cutscene_SetRoomData_8009B8A8(void *);
extern void Vehicle_Init_8009B4AC(void *, s32);
extern void MessageObj_BindModel_8007169C(void *);
extern void MessageObj_BindType2Model_800716F4(void *);
extern void Cutscene_SetRoomData49_8009B8C4(void *);
extern void Cutscene_SetRoomData50_8009B8D0(void *);
extern s32 Sound_RoomSwapsBGM_80086FD8(s32, s32);
extern void Sound_OpenBGM_80087460(void);
extern void Sound_StartBGM_80087534(void);
extern void Room_ApplyFog_80032418(void);
extern void Light_SetMode_80015D78(s32, s32, s32, s32);
extern void Sound_StartRoomLoops_80086618(void);
extern void Room_SetupModels_8003246C(void);
extern u8 *Room_BuildHalfMap_80043918(void);
extern void DebugMenu_Reset_8007D150(void);
extern void DebugMenu_SetupKakeru_8005CB3C(void);
extern void DebugMenu_SetupMonColor_8005CC78(void);
extern void DebugMenu_SetupColTest_8005CCFC(void);
extern void MessageWindow_Reset_8008DFC0(void);
extern void Collision_Init_80071D9C(void);
extern void Player_PlaceAtEntrance_80032BDC(void);
extern void Target_Clear_8007CDC0(void);
extern void Zako_InitRoom_800505E8(void);
extern void Monkeys_InitRoom_800395AC(void);
extern void Capture_InitModel_8007BD14(void);
extern void Projectiles_Init_80084B30(void);
extern void EnemyShots_Init_80059300(void);
extern void Effects_Init_80069560(void);
extern void RoomObjs_Init_80088750(void);
extern void Mechanisms_StartRoom_8005B558(void);
extern void Boss_Init_8005ABB0(void);
extern void Items_SpawnRoom_80083540(void);
extern void Gadget_SetupOnRoomEnter_8007B1CC(void);
extern void Room_BuildFadeTextures_8005E81C(Word8 *, s32, u32);
extern void RCCar_Remove_8009954C(void);

// Sets up room `room` (a room id) at `entrance`: records its kind
// (D_800EC410_game+0x812A) and level number (+0x812C), walks the room file's sections,
// restarts music when needed and runs the room initialisers (Monkeys_InitRoom,
// Projectiles_Init_80084B30, Items_SpawnRoom, ...). Game_Transition calls it for
// reasons 1, 2 and 0xD; the cutscene viewer module (bns 00D000) calls it too.
s32 Room_Enter_80031B80(s32 room, s32 entrance) {
    Word8 buf;
    s32 *tbl;
    s32 *tbl2;
    LvlHdr *p;
    u8 *q;
    s32 i;
    s32 t;
    u16 old;
    void *a;
    u8 *base;
    s32 *src;
    u32 *dst;
    s32 *e;
    s32 d;
    s32 x, y;
    s32 z;
    s32 o0, o1, o2, o3, o4;

    D_800A8B34_demoInputIdx = 0;

    if (room < 0x68) {
        if (room >= 0x63) {
            D_800A8B38_demoPlaying = 1;
            D_800EC410_game.frame = 0;
            D_800AE9D0_rand1 = 0x3039;
            D_800AE9D2_rand2 = 0xD432;
            D_800EC410_game.vibration = 0;
        } else {
            D_800A8B38_demoPlaying = 0;
        }
    } else {
        D_800A8B38_demoPlaying = 0;
    }

    if (D_800EC410_game.clearStatus == 2) {
        D_800AE9D0_rand1 = 0x3039;
        D_800EC410_game.frame = 0;
        D_800AE9D2_rand2 = 0xD432;
    }

    if (D_800EC410_game.transitionReq.b == 1) {
        D_800EC410_game.freezeFlags = 1;
    } else {
        D_800EC410_game.freezeFlags = 0;
    }

    Mem_Init_8008C0FC();
    tbl = (s32 *)0x801544C4;
    tbl2 = (s32 *)0x80154504;
    Mem_SetBumpPtr_8008C138(D_800E39A4_cdLoadEnd);
    old = D_800EC410_game.room;
    p = (LvlHdr *)(D_800EC410_game.roomHeader = (void *)(tbl[3] + 0x80154000));
    D_800EC410_game.stageKind = Room_Kind_80010CA4(room);
    D_800EC410_game.stage = Room_Stage_80010CC0(room);
    D_800EC410_game.room = room;
    D_800EC410_game.entrance = entrance;
    D_800EC410_game.playerMode = 0;
    D_800EC410_game.inputLock = 0;
    D_800EC410_game.unk82C0 = 0;
    D_800EC410_game.debugText = 0;
    D_800EC410_game.unk8270 = 0;
    D_800F4E90_hudPanelFlags[0] = 0x32;

    for (i = 0; i < 32; i++) {
        Matrix_Identity_8004639C(&D_800E9D20_boneMats[i]);
        Matrix_Identity_8004639C(&D_800F47F0_poseMats[i]);
    }

    Matrix_Identity_8004639C(&D_800E7980_viewMatrix);
    Matrix_Identity_8004639C(&D_800EC3F0_cameraRot);
    Vehicle_ClearFlags_8007B018();
    Vram_MoveList_80069148(0);
    Room_SetAreaBoxes_800433A0(0);
    MessageObj_ClearAll_80071600();
    Cutscene_SetRoomData_8009B8A8(0);

    for (i = 0; i < 8; i++) {
        t = p->sections[i].b;
        if (t == 0) {
            continue;
        }

        a = (s32 *)p + (p->sections[i].w >> 8);

        switch (t) {
        case 64:
            Vehicle_Init_8009B4AC(a, 1);
            D_800F51E0_gadgets.vehicleFlags |= 1;
            break;
        case 65:
            Vehicle_Init_8009B4AC(a, 2);
            D_800F51E0_gadgets.vehicleFlags |= 2;
            break;
        case 32:
            Vram_MoveList_80069148(a);
            break;
        case 16:
            MessageObj_BindModel_8007169C(a);
            break;
        case 17:
            MessageObj_BindType2Model_800716F4(a);
            break;
        case 8:
            Room_SetAreaBoxes_800433A0(a);
            break;
        case 48:
            Cutscene_SetRoomData_8009B8A8(a);
            break;
        case 49:
            Cutscene_SetRoomData49_8009B8C4(a);
            break;
        case 50:
            Cutscene_SetRoomData50_8009B8D0(a);
            break;
        }
    }

    base = (u8 *)0x80154000;
    D_800EC410_game.cameraTable = (void *)0x80102800;
    D_800EC410_game.zakoData = base + tbl[7];
    D_800EC410_game.itemData = base + tbl[6];
    D_800EC410_game.cameraData = base + tbl[5];
    D_800EC410_game.effData = base + tbl[9];
    D_800EC410_game.monkeyData = (s32)(base + tbl[8]);

    if (Sound_RoomSwapsBGM_80086FD8(room, (s16)old) != 0) {
        dst = (u32 *)D_800EC410_game.bgmSeq;
        src = (s32 *)(base + tbl[0]);

        for (i = 0; i < (u32)(*tbl2 + 3) >> 2; i++) {
            *dst++ = *src++;
        }

        if (D_800EC410_game.transitionReq.b == 2) {
            if (room == 0x4B || room == 4 || room == 3 || room == 0x21 || room == 0x22 || room == 0x1E ||
                room == 0x20 || room == 6 || room == 8 || room == 9 || room == 0xA) {
                Sound_OpenBGM_80087460();
                Sound_StartBGM_80087534();
            } else if (room == 0x48) {
                Sound_OpenBGM_80087460();
            }
        }
    }

    D_800EC410_game.stageData = (void *)0x80154000;
    D_800EC410_game.triggerZoneCount = *(s32 *)0x80154240;

    if (*(s32 *)0x80154240 == 0) {
        D_800EC410_game.triggerZones = 0;
    } else {
        D_800EC410_game.triggerZones = (void *)0x80154244;
    }

    D_800EC410_game.roomMap = (s32 *)p + p->roomMapOfs;
    o1 = ((s32 *)p)[p->offsetTableOfs + 1];
    o0 = ((s32 *)p)[p->offsetTableOfs];
    o2 = ((s32 *)p)[p->offsetTableOfs + 2];
    o3 = ((s32 *)p)[p->offsetTableOfs + 3];
    o4 = ((s32 *)p)[p->offsetTableOfs + 4];
    D_800EC410_game.floorNodes = (u8 *)&((s32 *)p)[p->offsetTableOfs] + o1 + 2;
    D_800EC410_game.floorGrid = (u8 *)((s32 *)p + p->offsetTableOfs) + o0 + 4;
    x = *(s16 *)((u8 *)&((s32 *)p)[p->offsetTableOfs] + o0);
    D_800EC410_game.gridW = x;
    y = *(s16 *)((u8 *)&((s32 *)p)[p->offsetTableOfs] + o0 + 2);
    D_800EC410_game.gridHalfX = x << 8;
    D_800EC410_game.gridH = y;
    D_800EC410_game.gridHalfZ = y << 8;
    D_800EC410_game.roomObjs = (u8 *)((s32 *)p + p->offsetTableOfs) + o2 + 2;
    D_800EC410_game.roomObjCount = *(u16 *)((u8 *)&((s32 *)p)[p->offsetTableOfs] + o2);
    D_800EC410_game.pathNodes = (u8 *)((s32 *)p + p->offsetTableOfs) + o3 + 2;
    D_800EC410_game.links = (u8 *)((s32 *)p + p->offsetTableOfs) + o4 + 2;
    D_800EC410_game.modelTable = (s32 *)p + p->modelTableOfs;
    D_800EC410_game.modelPlacements = (s32 *)p + p->modelPlacementsOfs + 1;
    D_800EC410_game.modelCount = ((s32 *)p)[p->modelPlacementsOfs];
    D_800EC410_game.mechanismGroups = (u8 *)0x80154004 + tbl[4];
    z = *(s32 *)(tbl[4] + 0x80154000);
    D_800EC410_game.mechanismGroupCount = z;
    D_800EC410_game.mechanisms = (u8 *)tbl[4] + (z * 8 + 0x80154004);
    D_800EC410_game.monColor = D_800AE9F4_monColorByRoom[room % 9];
    D_800EC060_roomGrid.fogColour = p->fogColour;

    if (p->fogOn != 0) {
        i = p->fogFar - p->fogNear;
        if (i <= 0) {
            i = 1;
        }

        D_800EC060_roomGrid.fogScale = 0x1000000 / i;
        D_800EC060_roomGrid.fogStart = p->fogNear;
    } else {
        D_800EC060_roomGrid.fogStart = 0x4B0;
        D_800EC060_roomGrid.fogScale = 0;
    }

    D_800EC060_roomGrid.fogScale = 0xF000;
    D_800EC060_roomGrid.modelFarZ = D_800EC060_roomGrid.fogStart * 4 + 0x400;
    Room_ApplyFog_80032418();
    Light_SetMode_80015D78(0, 0, 0, 0);
    Sound_StartRoomLoops_80086618();
    Room_SetupModels_8003246C();
    D_800EC060_roomGrid.halfMap = Room_BuildHalfMap_80043918();
    DebugMenu_Reset_8007D150();
    DebugMenu_SetupKakeru_8005CB3C();
    DebugMenu_SetupMonColor_8005CC78();
    DebugMenu_SetupColTest_8005CCFC();
    MessageWindow_Reset_8008DFC0();
    Collision_Init_80071D9C();
    Player_PlaceAtEntrance_80032BDC();
    Target_Clear_8007CDC0();
    Zako_InitRoom_800505E8();
    Monkeys_InitRoom_800395AC();
    Capture_InitModel_8007BD14();
    Projectiles_Init_80084B30();
    EnemyShots_Init_80059300();
    Effects_Init_80069560();
    RoomObjs_Init_80088750();
    Mechanisms_StartRoom_8005B558();
    Boss_Init_8005ABB0();
    Items_SpawnRoom_80083540();
    Gadget_SetupOnRoomEnter_8007B1CC();

    if (p->fadeTex != 0) {
        buf = D_800A48D0_fadeTexSrcRect;
        d = p->fadeR | (p->fadeG << 8);
        d |= p->fadeB << 16;
        d |= p->unk27 << 24;
        Room_BuildFadeTextures_8005E81C(&buf, 0, d);
    }

    RCCar_Remove_8009954C();
    return 0;
}
