// room_enter.c: entering a room: walking the room file's sections and running the room initialisers, the
// fog, the room's placed models, clearing words, the player's setup, idle animation and placement at an
// entrance, 0x80031B80-0x80032E48, Room_Enter .. Player_WarpToEntrance in address order. One of the
// developers' original files, recovered from the link layout: nop padding closes its text on both sides
// (1 word after Sony's LIBGTE patch code, 2 before Monkey_Rand at 0x80032E50), and its rodata and data both
// end in padding to a 16-byte boundary (12 bytes after D_800A49C0_strRtModelOver, 8 after
// D_800AE9F4_monColorByRoom; build/tu-map/main.tsv).
#include "ctx.h"
#include "roomgrid.h"
#include "game.h"
#include "gadget.h"
#include "roommodel.h"
#include "player.h"

// 8 bytes copied as one unaligned block.
typedef struct {
    u8 b[8];
} Bytes8;

// A section word of the room file: low byte the type, >> 8 the word offset.
typedef union {
    u32 w;
    u8 b;
} SectionWord;

// The room file header (Room_Enter_80031B80 walks its sections).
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
    SectionWord sections[8];            // 8 section words: low byte type, >> 8 word offset
} RoomFileHdr;

// The model emitters' settings in the scratchpad (0x1F8003C0).
typedef struct {
    u8 pad[0x3C0];
    u16 field3C0;
    u16 field3C2;
    u16 field3C4;
    u16 field3C6;
} EmitSettingsScratch;

// The room map: its size and data.
typedef struct {
    u16 w;
    u16 h;
    s32 n;
    u32 data[1];
} RoomMapHdr;

// A model placement record of the room file.
typedef struct {
    u16 model;
    u16 rot;                            // placement Y rotation: RotMatrixY (RotMatrixY, SDK) builds the type-3 model matrix from it; other types keep it in RoomModel.rotOrMtx
    u16 x;
    u16 y;
    u16 z;
    u16 padA;
} ModelPlacement;

// An entry of Game.modelTable.
typedef struct {
    u8 pad0[4];
    u16 hdrOfs;                         // word offset of the model header in Game.modelTable
} ModelTableEntry;

// An object's 16 bytes of model words.
typedef struct { u8 unk0[0x10]; } ModelWords16;

// An object file header: word offsets of its parts.
typedef struct ObjFileHdr {
    u16 unk0;
    u16 unk2;
    u16 framesOfs;                      // 0x04 word offset of the frame data
    u16 unk6;
    u16 statesOfs;                      // 0x08 word offset of the state table
    u16 unkA;
    u16 transitionsOfs;                 // 0x0C word offset of the transition list
    u16 unkE;
    u16 scriptOfs;                      // 0x10 word offset of the state script
    u16 unk12;
    u16 modelOfs;                       // 0x14 word offset of the model data
    u16 unk16;
    u16 animDataOfs;                    // 0x18 word offset of the object's animation data
} ObjFileHdr;

// The idle animation set D_800B4E30_idleAnim points at.
typedef struct IdleAnim {
    void *frames;                       // 0x00 animation frame data (PlayerAnimSet.frames; copied to Player.animData)
    void *states;                       // 0x04 state table (PlayerAnimSet.states)
    void *transitions;                  // 0x08 transition list (PlayerAnimSet.transitions)
    void *script;                       // 0x0C state script (PlayerAnimSet.script)
    u8 obj[0x18];                       // 0x10 start of the idle model's object header (model at +0x10, boneMats +0x24, animData +0x28, pos +0x34, animFrame +0x6C)
    void *animData;                     // 0x28 object +0x18: animation data
} IdleAnim;

// An entrance record as Room_GetEntrance_80010C3C copies it out (a 0x28-byte local; 0x24 bytes are copied).
typedef struct {
    s32 x;                              // 0x00 position x (Spike, Game.cameraAt)
    s32 y;                              // 0x04 position y (ground probe height)
    s32 z;                              // 0x08 position z
    s32 eyeX;                           // 0x0C camera eye x (Game.cameraEye)
    s32 eyeY;                           // 0x10 camera eye y
    s32 eyeZ;                           // 0x14 camera eye z
    s32 dirX;                           // 0x18 facing x (normalised into Player.dir)
    s32 dirY;                           // 0x1C facing y
    s32 dirZ;                           // 0x20 facing z
    s32 unk24;
} EntranceInfo;

// A 3 x s16 vector (6 bytes).
typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Vec3s16;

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
extern Bytes4 D_800AE9F4_monColorByRoom[];
extern Bytes8 D_800A48D0_fadeTexSrcRect;
extern RoomModel *D_800B4E24_roomModels;
extern MATRIX D_800E79C0_roomModelMats[];
extern u8 D_800A49C0_strRtModelOver[];
extern Player D_800EC2A0_player;
extern KakeruParams D_800EC0D0_kakeruParams;
extern GadgetModel D_800EC120_gadgetModels[];
extern ModelWords16 D_800F4CF0_itemModels[];
extern ModelWords16 D_800F46F0_monkeyAttachModels[];
extern PlayerAnimSet D_800F4EA0_playerAnimSets[];
extern s16 D_800F4E84_hudLastDamage;
extern IdleAnim *D_800B4E30_idleAnim;

void Room_ApplyFog_80032418(void);
s32 Room_SetupModels_8003246C(void);
void Player_SetIdleAnim_80032AFC(ObjFileHdr *file);
s32 Player_PlaceAtEntrance_80032BDC(void);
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
extern void Light_SetMode_80015D78(s32, s32, s32, s32);
extern void Sound_StartRoomLoops_80086618(void);
extern u8 *Room_BuildHalfMap_80043918(void);
extern void DebugMenu_Reset_8007D150(void);
extern void DebugMenu_SetupKakeru_8005CB3C(void);
extern void DebugMenu_SetupMonColor_8005CC78(void);
extern void DebugMenu_SetupColTest_8005CCFC(void);
extern void MessageWindow_Reset_8008DFC0(void);
extern void Collision_Init_80071D9C(void);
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
extern void Room_BuildFadeTextures_8005E81C(Bytes8 *, s32, u32);
extern void RCCar_Remove_8009954C(void);
extern void SetFarColor(u8 arg0, u8 arg1, u8 arg2);
extern RoomModel *Mem_BumpAlloc_8008C298(s32);
extern void RoomModel_Bind_80015C54(RoomModel *, void *);
extern s16 Room_AreaMaskAt_8004628C(s16, s16, s16, s32);
extern void RotMatrixY(s32, MATRIX *);
extern void printf(u8 *);
extern void exit(s32);
extern void Model_BindWide_80015B50(Player *, void *);
extern void Model_BindRigid_80015D30(void *, void *);
extern void TimeNet_InitModel_80099090(void *);
extern void Model_Bind_80015AE0(void *, void *);
extern s16 Ground_GetHeight_80043420(s32 arg0, s32 arg1, s32 arg2);
extern void Collision_Set_80071EA4(s32, void *, void *);
extern s32 Room_GetEntrance_80010C3C(s32 room, s32 idx, EntranceInfo *dst);
extern void VectorNormalSS(void *, void *);
extern void Camera_InitRoom_80047774(void);

// ---- Entering a room -----------------------------------------------------

// Sets up room `room` (a room id) at `entrance`: records its kind
// (D_800EC410_game+0x812A) and level number (+0x812C), walks the room file's sections,
// restarts music when needed and runs the room initialisers (Monkeys_InitRoom,
// Projectiles_Init_80084B30, Items_SpawnRoom, ...). Game_Transition calls it for
// reasons 1, 2 and 0xD; the cutscene viewer module (bns 00D000) calls it too.
s32 Room_Enter_80031B80(s32 room, s32 entrance) {
    Bytes8 buf;
    s32 *tbl;
    s32 *tbl2;
    RoomFileHdr *p;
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
    p = (RoomFileHdr *)(D_800EC410_game.roomHeader = (void *)(tbl[3] + 0x80154000));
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

// Applies the room fog: SetFarColor with D_800EC060_roomGrid +0x1C..+0x1E and copies fog scale/start +0x24/+0x28 into scratchpad +0x3C0/+0x3C2 (clut offset +0x3C4 and +0x3C6 zeroed). Callers: Room_Enter, Title_Main, LevelSelect_Main, CardMenu_Init, MonkeyBook_Init.
void Room_ApplyFog_80032418(void) {
    u16 scale;
    u16 start;
    EmitSettingsScratch *regs = (EmitSettingsScratch *)0x1F800000;

    SetFarColor(D_800EC060_roomGrid.fogColour.r, D_800EC060_roomGrid.fogColour.g, D_800EC060_roomGrid.fogColour.b);
    scale = D_800EC060_roomGrid.fogScale;
    start = D_800EC060_roomGrid.fogStart;
    regs->field3C6 = 0;
    regs->field3C4 = 0;
    regs->field3C0 = scale;
    regs->field3C2 = start;
}

// Room_Enter step: sets up the room's placed models (list D_800EC410_game+0x8230,
// count +0x8288) into D_800B4E24_roomModels, and the ground grid of D_800EC060_roomGrid unless header bit 1 is set;
// more than 0x20 type-3 (own matrix) models prints "RT Model Over!!" and exits.
s32 Room_SetupModels_8003246C(void) {
    s32 i;
    s32 cnt;
    MATRIX *mp;
    RoomModel *o;
    s32 x, y, z;

    D_800EC060_roomGrid.w = ((RoomMapHdr *)D_800EC410_game.roomMap)->w;
    D_800EC060_roomGrid.d = ((RoomMapHdr *)D_800EC410_game.roomMap)->h;

    if (!(*(u32 *)D_800EC410_game.roomHeader & 2)) {
        D_800EC060_roomGrid.colourCount = ((RoomMapHdr *)D_800EC410_game.roomMap)->n;
        D_800EC060_roomGrid.cells = ((RoomMapHdr *)D_800EC410_game.roomMap)->data;
        D_800EC060_roomGrid.colours = &((RoomMapHdr *)D_800EC410_game.roomMap)->data[D_800EC060_roomGrid.w * D_800EC060_roomGrid.d];
        D_800EC060_roomGrid.colourIndices = &((RoomMapHdr *)D_800EC410_game.roomMap)->data[D_800EC060_roomGrid.w * D_800EC060_roomGrid.d] + D_800EC060_roomGrid.colourCount;
        D_800EC060_roomGrid.heights = (s16 *)(D_800EC060_roomGrid.colourIndices + D_800EC060_roomGrid.w * D_800EC060_roomGrid.d * 2);
    }

    // o is never read; the extra temp swaps s0/s1 in the prologue, needed for the byte match
    D_800B4E24_roomModels = (o = Mem_BumpAlloc_8008C298(D_800EC410_game.modelCount << 5));

    for (i = cnt = 0; i < D_800EC410_game.modelCount; i++) {
        RoomModel_Bind_80015C54(&D_800B4E24_roomModels[i], (u8 *)D_800EC410_game.modelTable + ((ModelTableEntry *)((u8 *)D_800EC410_game.modelTable + ((ModelPlacement *)D_800EC410_game.modelPlacements)[i].model * 4))->hdrOfs * 4);
        x = D_800B4E24_roomModels[i].posX = ((ModelPlacement *)D_800EC410_game.modelPlacements)[i].x;
        y = D_800B4E24_roomModels[i].posY = ((ModelPlacement *)D_800EC410_game.modelPlacements)[i].y;
        z = D_800B4E24_roomModels[i].posZ = ((ModelPlacement *)D_800EC410_game.modelPlacements)[i].z;

        switch (*D_800B4E24_roomModels[i].model & 0xFF) {
        case 4:
        case 5:
            D_800B4E24_roomModels[i].areaMask = -1;
            break;
        default:
            D_800B4E24_roomModels[i].areaMask = Room_AreaMaskAt_8004628C(x, y, z, 0);
            break;
        }

        if ((*D_800B4E24_roomModels[i].model & 0xF) != 3) {
            D_800B4E24_roomModels[i].rotOrMtx = ((ModelPlacement *)D_800EC410_game.modelPlacements)[i].rot;
        } else {
            D_800B4E24_roomModels[i].rotOrMtx = (s32)&D_800E79C0_roomModelMats[cnt];
            Matrix_Identity_8004639C(&D_800E79C0_roomModelMats[cnt]);
            RotMatrixY(((ModelPlacement *)D_800EC410_game.modelPlacements)[i].rot, &D_800E79C0_roomModelMats[cnt]);

            if (++cnt > 0x20) {
                printf(D_800A49C0_strRtModelOver);
                exit(1);
            }
        }

        *D_800B4E24_roomModels[i].model &= 0xFFFF1FFF;
    }

    return 0;
}

// Mem_ZeroWords_80032728 - verified byte-identical
void Mem_ZeroWords_80032728(int *arr, int count) {
    int i = 0;

    if (count <= 0) return;

    do {
        *arr = 0;
        i++;
        arr++;
    } while (i < count);
}

// ---- The player ----------------------------------------------------------

s32 Player_Init_8003274C(void) {
    u16 *hdr;
    s32 i;
    s32 n;
    u16 *tbl;

    hdr = (u16 *)0x80103000;
    i = 0;

    D_800EC410_game.playerModel = (u8 *)hdr + hdr[2] * 4;
    D_800EC410_game.gadgetModels = (u16 *)((u8 *)hdr + hdr[4] * 4);
    D_800EC410_game.itemModelTable = (s32 *)((u8 *)hdr + hdr[6] * 4);
    D_800EC410_game.monkeyAttachModelTable = (s32 *)((u8 *)hdr + hdr[8] * 4);
    D_800EC410_game.playerAnim = (s32)((u8 *)hdr + hdr[10] * 4);

    do {
        D_800F4EA0_playerAnimSets[i].frames = (s32)((u8 *)hdr + hdr[i * 8 + 10] * 4);
        D_800F4EA0_playerAnimSets[i].states = (PlayerAnimState *)((u8 *)hdr + hdr[i * 8 + 12] * 4);
        D_800F4EA0_playerAnimSets[i].transitions = (s32)((u8 *)hdr + hdr[i * 8 + 14] * 4);
        D_800F4EA0_playerAnimSets[i].script = (s32)((u8 *)hdr + hdr[i * 8 + 16] * 4);
        i++;
    } while (i < 10);

    Player_SetIdleAnim_80032AFC(0);

    D_800EC410_game.unk8246 = 6;
    D_800EC2A0_player.animData = D_800EC410_game.playerAnim;
    Model_BindWide_80015B50(&D_800EC2A0_player, D_800EC410_game.playerModel);

    D_800EC2A0_player.dir.pad = 1;
    D_800EC2A0_player.height = 0x100;
    D_800EC2A0_player.cookies = 5;
    D_800F4E84_hudLastDamage = 0;
    D_800EC2A0_player.animSpeed = 0x1000;
    D_800EC2A0_player.moveX = 0;
    D_800EC2A0_player.moveY = 0;
    D_800EC2A0_player.moveZ = 0;
    D_800EC2A0_player.velX = 0;
    D_800EC2A0_player.velY = 0;
    D_800EC2A0_player.velZ = 0;
    D_800EC2A0_player.prevVelX = 0;
    D_800EC2A0_player.prevVelY = 0;
    D_800EC2A0_player.prevVelZ = 0;
    D_800EC2A0_player.contact = 0;
    D_800EC2A0_player.flags = 0;
    D_800EC2A0_player.surface = 0;
    D_800EC2A0_player.idleTimer = 0;
    D_800EC2A0_player.squashTimer = 0;
    D_800EC2A0_player.groundY = 0;
    *(s32 *)&D_800EC2A0_player.area = 0;
    D_800EC2A0_player.stateFlags = 0;
    *(s32 *)D_800EC2A0_player.colour = 0xFFFFFF;
    *(s32 *)D_800EC2A0_player.colourTarget = 0xFFFFFF;

    D_800EC0D0_kakeruParams.vrsn = 0;
    D_800EC0D0_kakeruParams.gravt = 0xAD;
    D_800EC0D0_kakeruParams.jump1 = -0x672;
    D_800EC0D0_kakeruParams.jump2 = -0x29E;
    D_800EC0D0_kakeruParams.jump3 = -0x690;
    D_800EC0D0_kakeruParams.jump4 = 0x500;
    D_800EC0D0_kakeruParams.flyT = 1;
    D_800EC0D0_kakeruParams.tobim = 0xC8;
    D_800EC0D0_kakeruParams.jumpm = 0x780;
    D_800EC0D0_kakeruParams.runsp = 0x3F2;
    D_800EC0D0_kakeruParams.jusp1 = 0x64;
    D_800EC0D0_kakeruParams.jusp2 = 0x50;
    D_800EC0D0_kakeruParams.jusp3 = 0x3C;
    D_800EC0D0_kakeruParams.tobup = -0x76C;
    D_800EC0D0_kakeruParams.tobjp = -0x15AE;
    D_800EC0D0_kakeruParams.tobnp = -0x1158;
    D_800EC0D0_kakeruParams.tobdm = -0x78;
    D_800EC0D0_kakeruParams.toblt = 0xA5A;

    D_800EC410_game.gadgetModelCount = D_800EC410_game.gadgetModels[0] - 1;
    for (i = 0; i < (s32)D_800EC410_game.gadgetModelCount; i++) {
        tbl = D_800EC410_game.gadgetModels;
        Model_BindRigid_80015D30(&D_800EC120_gadgetModels[i], (u8 *)tbl + tbl[i * 2 + 2] * 4);
    }

    tbl = D_800EC410_game.gadgetModels;
    TimeNet_InitModel_80099090((u8 *)tbl + tbl[i * 2 + 2] * 4);

    n = D_800EC410_game.itemModelTable[0];
    for (i = 0; i < n; i++) {
        tbl = (u16 *)D_800EC410_game.itemModelTable;
        Model_BindRigid_80015D30(&D_800F4CF0_itemModels[i], (u8 *)tbl + tbl[i * 2 + 2] * 4);
    }

    n = D_800EC410_game.monkeyAttachModelTable[0];
    for (i = 0; i < n; i++) {
        tbl = (u16 *)D_800EC410_game.monkeyAttachModelTable;
        Model_BindRigid_80015D30(&D_800F46F0_monkeyAttachModels[i], (u8 *)tbl + tbl[i * 2 + 2] * 4);
    }

    return 0;
}

// Installs the CD-loaded idle-animation file (Player_SetMode(10) passes D_800B4E30_idleAnim->file): section offsets +4..+0x18 into D_800B4E30_idleAnim and D_800F4EA0_playerAnimSets[10]; NULL clears D_800B4E30_idleAnim, idleAnimQueued, idleAnimReady and idleTimer.
void Player_SetIdleAnim_80032AFC(ObjFileHdr *file) {
    void *temp;

    if (file == 0) {
        D_800B4E30_idleAnim = 0;
        D_800EC2A0_player.idleAnimQueued = 0;
        D_800EC2A0_player.idleAnimReady = 0;
        D_800EC2A0_player.idleTimer = 0;
        return;
    }

    temp = (u32 *)file + file->framesOfs;
    D_800B4E30_idleAnim->frames = temp;
    D_800F4EA0_playerAnimSets[10].frames = (s32)temp;
    temp = (u32 *)file + file->statesOfs;
    D_800B4E30_idleAnim->states = temp;
    D_800F4EA0_playerAnimSets[10].states = temp;
    temp = (u32 *)file + file->transitionsOfs;
    D_800B4E30_idleAnim->transitions = temp;
    D_800F4EA0_playerAnimSets[10].transitions = (s32)temp;
    temp = (u32 *)file + file->scriptOfs;
    D_800B4E30_idleAnim->script = temp;
    D_800F4EA0_playerAnimSets[10].script = (s32)temp;
    Model_Bind_80015AE0(D_800B4E30_idleAnim->obj, (u32 *)file + file->modelOfs);
    D_800B4E30_idleAnim->animData = (u32 *)file + file->animDataOfs;
}

s32 Player_PlaceAtEntrance_80032BDC(void) {
    EntranceInfo entrance;
    Vec3s16 dir;
    s16 temp;

    Room_GetEntrance_80010C3C(D_800EC410_game.room, D_800EC410_game.entrance, &entrance);
    D_800EC410_game.cameraEye.vx = entrance.eyeX;
    D_800EC410_game.cameraEye.vy = entrance.eyeY;
    D_800EC410_game.cameraEye.vz = entrance.eyeZ;
    D_800EC410_game.cameraAt.vx = entrance.x;
    D_800EC410_game.cameraAt.vy = entrance.y;
    D_800EC410_game.cameraAt.vz = entrance.z;
    D_800EC2A0_player.rootTrans[0] = D_800EC2A0_player.posX = entrance.x;
    D_800EC2A0_player.rootTrans[2] = D_800EC2A0_player.posZ = entrance.z;
    temp = Ground_GetHeight_80043420(entrance.x, entrance.y, entrance.z);
    D_800EC2A0_player.rootTrans[1] = temp;
    D_800EC2A0_player.groundY = temp;
    D_800EC2A0_player.posY = temp;
    D_800EC2A0_player.radius = 0x40;
    D_800EC2A0_player.attack = 1;
    D_800EC2A0_player.animFrame = 0;
    D_800EC2A0_player.state = 0;
    D_800EC2A0_player.blendTimer = 0;
    D_800EC2A0_player.stateFlags = 0;
    D_800EC2A0_player.moveX = 0;
    D_800EC2A0_player.moveY = 0;
    D_800EC2A0_player.moveZ = 0;
    D_800EC2A0_player.prevVelX = 0;
    D_800EC2A0_player.prevVelZ = 0;
    D_800EC2A0_player.accelX = 0;
    D_800EC2A0_player.accelZ = 0;
    D_800EC2A0_player.collFlags = 0x200;
    D_800EC2A0_player.floorObj = -1;
    D_800EC2A0_player.envMapDraw = 0;
    D_800EC2A0_player.animData = D_800EC410_game.playerAnim;
    dir.x = entrance.dirX;
    dir.y = entrance.dirY;
    dir.z = entrance.dirZ;
    VectorNormalSS(&dir, &dir);
    D_800EC2A0_player.yAxis.vy = 0x1000;
    D_800EC2A0_player.yAxis.vx = 0;
    D_800EC2A0_player.yAxis.vz = 0;
    D_800EC2A0_player.boneMats = (s32)D_800E9D20_boneMats;
    D_800EC2A0_player.dir.vx = dir.x;
    D_800EC2A0_player.dir.vy = dir.y;
    D_800EC2A0_player.dir.vz = dir.z;
    Collision_Set_80071EA4(1, &D_800EC2A0_player.posX, &D_800EC2A0_player);
    Camera_InitRoom_80047774();
    return 0;
}

s32 Player_WarpToEntrance_80032D58(s16 dirSign, s16 room, s16 entrance) {
    EntranceInfo info;
    SVECTOR dir;
    s32 x;
    s32 z;
    s32 temp;

    // room matters only here: Room_GetEntrance ignores its room argument
    if (room == 0x3D) {
        entrance = 0;
    }

    Room_GetEntrance_80010C3C(room, entrance, &info);
    x = info.x;
    z = info.z;
    D_800EC2A0_player.posX = x;
    D_800EC2A0_player.rootTrans[0] = x;
    D_800EC2A0_player.posZ = z;
    D_800EC2A0_player.rootTrans[2] = z;
    temp = Ground_GetHeight_80043420(x, info.y, z);
    D_800EC2A0_player.posY = temp;
    D_800EC2A0_player.rootTrans[1] = temp;
    D_800EC2A0_player.groundY = temp;
    dir.vx = dirSign * info.dirX;
    dir.vy = dirSign * info.dirY;
    dir.vz = dirSign * info.dirZ;
    VectorNormalSS(&dir, &dir);
    D_800EC2A0_player.dir.vx = dir.vx;
    D_800EC2A0_player.dir.vy = dir.vy;
    D_800EC2A0_player.dir.vz = dir.vz;
    return 0;
}
