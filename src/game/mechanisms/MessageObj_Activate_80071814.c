#include "ctx.h"
#include "hud.h"

typedef u32 Sub4;

typedef struct {
    Sub4 loc;                           // CdlLOC of the file (CdIntToPos via Cd_FilePos_80012C0C)
    u32 size;                           // file size in bytes
    u8 unk8[0x10];
} Struct10;

typedef struct {
    s16 type;                           // MessageObjEntry.type
    s16 angle;                          // MessageObjEntry.angle
    u16 posX;                           // MessageObjEntry.pos.vx
    u16 posY;                           // MessageObjEntry.pos.vy
    u16 posZ;                           // MessageObjEntry.pos.vz
    s16 dropCooldown;                   // MessageObjEntry.pos.pad: the cookie jar's drop cooldown (90 frames)
    s16 dirX;                           // MessageObjEntry.dir.vx
    s16 dirY;                           // MessageObjEntry.dir.vy
    s16 dirZ;                           // MessageObjEntry.dir.vz
    s16 unk12;
    s16 timer;                          // MessageObjEntry.timer (animation frame)
    u16 state;                          // MessageObjEntry.state: 1 = activated
} StructBBDF4;

typedef struct {
    u8 unk0[0x144];
    s32 text;                           // MessageObjs.text, the 0x800 text buffer
    u8 unk148;
    u8 readState;                       // MessageObjs.readState (1 = text loading)
    u8 textLoaded;                      // MessageObjs.textLoaded, the CD read's done flag
    u8 unk14B;
} StructBBD10;

typedef struct {
    u8 mode;                            // CdlSetmode parameter (0x80 = CdlModeSpeed, LIBCD.H)
    u8 unk1;
    u8 unk2;
    u8 unk3;
    s32 unk4;
} Struct8;

typedef struct {
    s32 loc;                            // CdlLOC of the message sector
    s32 dest;                           // read destination
    s32 count;                          // sectors to read
    s32 unkC;
} Struct25C80;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 loadPhase;                      // CdManager.loadPhase
    s32 unkC;
    s32 seekSector;                     // CdManager.seekSector (-1 = none)
} StructE3950;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

extern StructBBDF4 D_800BBDF4_messageEntries[];
extern u8 D_800E3994_cdResult[];
extern HudPanels D_800F4E70_hudPanels;

extern void Game_Transition_8005D130(s32 a0, s32 a1, s32 a2);
extern void Sound_PlaySE_800878D0(s32);
extern void Player_SetMode_8007B3D4(s32 arg0);
extern void Cd_FilePos_80012C0C(Struct10 *arg0, u16 arg1);
extern void Items_Drop_80083B78(s32, void *, s32, s32);
extern u8 *Mem_Smalloc_8008C17C();
extern void Cd_Queue_80012360(s32 arg0, void *arg1, void *arg2, void *arg3);
extern void Camera_EndRadarView_80048768(void);
extern s32 MessageWindow_IsOpen_8008E01C(void);
extern void MessageWindow_Open_8008DFCC(void);
extern s32 CdPosToInt(Struct10 *);
extern void CdIntToPos(s32, Struct25C80 *);
extern void Camera_ExitLook_80048450(void);

// MessageObj_Update calls it when Spike comes within range (or hits the object, in its later states). Types 0/1: opens MessageWindow, reads sector msgNo of CD file 0x14 into a 0x800 buffer, Game_Transition(3), Player_SetMode(0xB) (input freeze), and starts the model animation at frame 0x1D (MessageObj_DrawAll plays it to 0x58, then back to the 0-0x1C idle loop). Type 2 (MSGOBJ_COOKIE_JAR, the cookie jar): drops three item-1 pickups (cookies) 0x140 above it (90-frame cooldown), animation from frame 0x3A. SE 0xF.
void MessageObj_Activate_80071814(s32 idx, s32 msgNo) {
    Struct8 cdMode;
    Struct25C80 readReq;
    Struct10 file;
    Vec3s dropPos;
    StructBBDF4 *e;
    StructBBD10 *g;
    StructE3950 *h;

    e = &D_800BBDF4_messageEntries[idx];
    switch (e->type) {
    case 0:
    case 1:
        if (e->state == 1) {
            return;
        }

        if (MessageWindow_IsOpen_8008E01C() != 0) {
            return;
        }

        g = (StructBBD10 *)((u8 *)D_800BBDF4_messageEntries - 0xE4);
        MessageWindow_Open_8008DFCC();
        e->state = 1;
        e->timer = 0x1D;
        g->text = (s32)Mem_Smalloc_8008C17C(0x800);
        g->textLoaded = 0;
        Cd_FilePos_80012C0C(&file, 0x14);
        CdIntToPos(CdPosToInt(&file) + msgNo, &readReq);
        cdMode.mode = 0x80;
        Cd_Queue_80012360(0xE, &cdMode, D_800E3994_cdResult, 0);
        readReq.dest = g->text;
        readReq.count = 1;
        Cd_Queue_80012360(2, &readReq, D_800E3994_cdResult, 0);
        Cd_Queue_80012360(0x20, &readReq, D_800E3994_cdResult, (u8 *)D_800BBDF4_messageEntries + 0x66);
        g->readState = 1;
        Game_Transition_8005D130(3, 0, 0);
        h = (StructE3950 *)((u8 *)D_800E3994_cdResult - 0x44);
        h->loadPhase = 0;
        h->seekSector = -1;
        Player_SetMode_8007B3D4(0xB);
        D_800F4E70_hudPanels.flags &= ~0x10;
        Camera_ExitLook_80048450();
        Camera_EndRadarView_80048768();
        break;
    case 2:
        if (e->state != 0) {
            return;
        }

        if (e->dropCooldown > 0) {
            return;
        }

        e->state = 1;
        e->timer = 0x3A;
        e->dropCooldown = 0x5A;
        dropPos.x = e->posX;
        dropPos.y = e->posY - 0x140;
        dropPos.z = e->posZ;
        Items_Drop_80083B78(1, &dropPos, 3, 0);
        Items_Drop_80083B78(1, &dropPos, 3, 0);
        Items_Drop_80083B78(1, &dropPos, 3, 0);
        break;
    default:
        return;
    }

    Sound_PlaySE_800878D0(0xF);
}
