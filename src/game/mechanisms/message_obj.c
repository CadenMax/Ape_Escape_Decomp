// message_obj.c: the room's message objects (the up-to-four animated objects that open a message or, as the
// cookie jar, drop cookies: clearing, the two models from room-file sections 16 and 17, adding, activating
// with the CD read of the message text, and the per-frame animate and draw), 0x80071600-0x80071D7C,
// MessageObj_ClearAll .. MessageObj_DrawAll in address order. One of the developers' original files,
// recovered from the link layout: nop padding closes the text on both sides (3 words after
// Effect_UpdateDebris, 1 before Ground_CountQuery at 0x80071D80); its bss (D_800BBD10_messageObjs) is its own
// (build/tu-map/main.tsv). The file name is ours, from the MessageObj_ prefix; no string names it. One
// setting builds the whole file: GCC 2.8.1 -O2 -G0 -mhard-float (the loop-invariant hoisting pin) with GNU as
// (tools/compiler_assignments.json).
#include "ctx.h"
#include "roomobj.h"
#include "cd.h"
#include "hud.h"
#include "gte_extra.h"
#include "game.h"

// DQA = 0x40, DQB = 0 through $t0 (hand-written, gte_extra.h style)
#define gte_SetDQ40( ) __asm__ volatile (  \
        "addiu  $8, $0, 0x40;"             \
        "ctc2   $8, $27;"                  \
        "addu   $8, $0, $0;"               \
        "ctc2   $8, $28"                   \
        : : : "$8" )
// MAC0, SZ3, SXY2 read into general registers
#define gte_ReadMac0SZ3SXY2( r0, r1, r2 ) __asm__ volatile ( \
        "mfc2   %0, $24;"                                    \
        "mfc2   %1, $19;"                                    \
        "mfc2   %2, $14"                                     \
        : "=r"( r0 ), "=r"( r1 ), "=r"( r2 ) )

// The header of a model section of the room file (sections 16 and 17).
typedef struct {
    u8 pad0[4];
    u16 modelOfs;                       // word offset of the model data in the section
    u16 unk6;
    u16 animOfs;                        // word offset of the animation data
} ModelSection;

// A file's position and size as Cd_FilePos_80012C0C fills it in.
typedef struct {
    u32 loc;                            // CdlLOC of the file (CdIntToPos via Cd_FilePos_80012C0C)
    u32 size;                           // file size in bytes
    u8 unk8[0x10];
} CdFileLoc;

// A MessageObjEntry (include/roomobj.h) as MessageObj_Activate reads it (D_800BBDF4_messageEntries).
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
} MessageEntryFields;

// The CdlSetmode parameter of a queued command.
typedef struct {
    u8 mode;                            // CdlSetmode parameter (0x80 = CdlModeSpeed, LIBCD.H)
    u8 unk1;
    u8 unk2;
    u8 unk3;
    s32 unk4;
} CdModeParam;

// The parameter of a queued data read (command 0x20).
typedef struct {
    s32 loc;                            // CdlLOC of the message sector
    s32 dest;                           // read destination
    s32 count;                          // sectors to read
    s32 unkC;
} CdReadParam;

// A position as three s16.
typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

extern MessageObjs D_800BBD10_messageObjs;
extern HudPanels D_800F4E70_hudPanels;
extern u8 D_800BBE59_messageReadState;
extern MessageEntryFields D_800BBDF4_messageEntries[];
extern u8 D_800E3994_cdResult[];
extern MessageObjModel D_800BBD14_messageModel;
extern MessageObjModel D_800BBD84_messageModel2;
extern Game D_800EC410_game;
extern MATRIX D_800E7980_viewMatrix;
extern s32 D_800E7DC0_projVerts[];

extern void Mem_Sfree_8008C144(s32 a0);
extern s32 MessageWindow_IsOpen_8008E01C(void);
extern void Model_Bind_80015AE0(void *, void *);
extern void exit(s32) __attribute__((noreturn));
extern s16 rsin(s32);
extern s16 rcos(s32);
extern void Game_Transition_8005D130(s32 a0, s32 a1, s32 a2);
extern void Sound_PlaySE_800878D0(s32);
extern void Player_SetMode_8007B3D4(s32 arg0);
extern void Cd_FilePos_80012C0C(CdFileLoc *arg0, u16 arg1);
extern void Items_Drop_80083B78(s32, void *, s32, s32);
extern u8 *Mem_Smalloc_8008C17C();
extern void Cd_Queue_80012360(s32 arg0, void *arg1, void *arg2, void *arg3);
extern void Camera_EndRadarView_80048768(void);
extern void MessageWindow_Open_8008DFCC(void);
extern s32 CdPosToInt(CdFileLoc *);
extern void CdIntToPos(s32, CdReadParam *);
extern void Camera_ExitLook_80048450(void);
extern void SetRotMatrix(MATRIX *);
extern void SetTransMatrix(MATRIX *);
extern void Matrix_FromDirXZ_80014824(void *, s32);
extern void Model_PoseBones_800157A0(MessageObjModel *, s32);
extern void Model_ProjectVerts_80016A80(MessageObjModel *);
extern void Model_DrawWithClut_80017DB4(void *, s32 *, MessageObjModel *, s32);
extern void Shadow_Draw_8001F624(s32 *, s32, s32, s32);
extern void Player_EndFreeze_8007BCFC(void);
extern void MessageWindow_SetText_8008E000(s32);

// Room_Enter: D_800BBD10_messageObjs.count = 0 and D_800BBD10_messageObjs.readState = 0 (the up-to-4-entry animated-object list drawn by MessageObj_DrawAll_80071A58).
void MessageObj_ClearAll_80071600(void) {
    D_800BBD10_messageObjs.count = 0;
    D_800BBD10_messageObjs.readState = 0;
}

// Frees the 0x800 message text buffer D_800BBD10_messageObjs.text (Mem_Sfree), clears readState and sets D_800F4E70_hudPanels.flags bit 0x10 again; MessageObj_DrawAll_80071A58 runs it when the message window closes.
void MessageObj_FreeText_80071614(void) {
    Mem_Sfree_8008C144(D_800BBD10_messageObjs.text);
    D_800BBD10_messageObjs.readState = 0;
    D_800F4E70_hudPanels.flags = D_800F4E70_hudPanels.flags | 0x10;
}

// Returns 1 when the message playback state D_800BBE59_messageReadState is 2 (text shown) and MessageWindow_IsOpen() is 0.
s32 MessageObj_IsReadDone_8007165C(void) {
    s32 temp;

    if (D_800BBE59_messageReadState == 2) {
        temp = MessageWindow_IsOpen_8008E01C();
        if (temp == 0) {
            return 1;
        }
    }

    return 0;
}

// Room_Enter room-file section 16: builds model D_800BBD14_messageModel (Model_Bind_80015AE0) and its animation pointer; used by MessageObj_DrawAll_80071A58 for entry types 0/1.
void MessageObj_BindModel_8007169C(ModelSection *sec) {
    Model_Bind_80015AE0(&D_800BBD14_messageModel, (void *)((s32)sec + sec->modelOfs * 4));
    D_800BBD14_messageModel.animData = (s32)((s32)sec + sec->animOfs * 4);
}

// Room_Enter room-file section 17: builds model D_800BBD84_messageModel2; used by MessageObj_DrawAll_80071A58 for every entry type except 0 and 1.
void MessageObj_BindType2Model_800716F4(ModelSection *sec) {
    Model_Bind_80015AE0(&D_800BBD84_messageModel2, (void *)((char *)sec + sec->modelOfs * 4));
    D_800BBD84_messageModel2.animData = (s32)((char *)sec + sec->animOfs * 4);
}

// Adds {type, pos, angle} to D_800BBD10_messageObjs.entries (max 4, else exit(1)) and returns its index; only caller the mechanism handler MessageObj_Init_80091140, which skips it in timed stages (Stage_IsTimed).
s32 MessageObj_Add_8007174C(s32 type, SVECTOR *pos, s32 angle) {
    s32 count;
    MessageObjEntry *entry;

    count = D_800BBD10_messageObjs.count;
    if (count == 4) {
        exit(1);
    }

    entry = &D_800BBD10_messageObjs.entries[count];
    entry->type = type;
    entry->angle = angle;
    entry->pos = *pos;
    entry->timer = 0;
    entry->state = 0;
    entry->dir.vx = rsin(angle);
    entry->dir.vy = 0;
    entry->dir.vz = rcos(angle);
    entry->pos.pad = 0;
    D_800BBD10_messageObjs.count = count + 1;
    return count;
}

// MessageObj_Update calls it when Spike comes within range (or hits the object, in its later states). Types 0/1: opens MessageWindow, reads sector msgNo of CD file 0x14 into a 0x800 buffer, Game_Transition(3), Player_SetMode(0xB) (input freeze), and starts the model animation at frame 0x1D (MessageObj_DrawAll plays it to 0x58, then back to the 0-0x1C idle loop). Type 2 (MSGOBJ_COOKIE_JAR, the cookie jar): drops three item-1 pickups (cookies) 0x140 above it (90-frame cooldown), animation from frame 0x3A. SE 0xF.
void MessageObj_Activate_80071814(s32 idx, s32 msgNo) {
    CdModeParam cdMode;
    CdReadParam readReq;
    CdFileLoc file;
    Vec3s dropPos;
    MessageEntryFields *e;
    MessageObjs *g;
    CdManager *h;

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

        g = (MessageObjs *)((u8 *)D_800BBDF4_messageEntries - 0xE4);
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
        h = (CdManager *)((u8 *)D_800E3994_cdResult - 0x44);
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

// Called by Game_InGame on every non-exit frame (transitionReq != 6): animates and draws the up-to-4 message objects D_800BBD10_messageObjs with the models of room sections 16/17, shows the text once loaded (MessageWindow_SetText), and ends the playback when the window closes.
void MessageObj_DrawAll_80071A58(void) {
    MessageObjEntry *e;
    MessageObjModel *o;
    s32 n;
    s32 i;
    s32 t;
    s32 r;
    s32 z;
    s32 sxy;
    s32 x, y;
    s32 flag;
    MessageObjs *b;

    n = D_800BBD10_messageObjs.count;
    if (n == 0) {
        return;
    }

    for (i = 0; i < n; i++) {
        e = &D_800BBD10_messageObjs.entries[i];
        SetRotMatrix(&D_800E7980_viewMatrix);
        SetTransMatrix(&D_800E7980_viewMatrix);
        gte_ldv0_m(&e->pos);
        gte_SetDQ40();
        gte_rtps();
        t = e->timer + 1;

        switch (e->type) {
        case 0:
        case 1:
            switch (e->state) {
            case 0:
                if (t >= 0x1D) {
                    t = 0;
                }
                break;
            case 1:
                if (t >= 0x59) {
                    t = 0;
                    e->state = 0;
                }
                break;
            }

            D_800BBD10_messageObjs.models[0].animFrame = t;
            break;
        case 2:
            switch (e->state) {
            case 0:
                if (t >= 0x3A) {
                    t = 0;
                }
                break;
            case 1:
                if (t >= 0x58) {
                    t = 0;
                    e->state = 0;
                }
                break;
            }

            D_800BBD10_messageObjs.models[1].animFrame = t;

            if (e->pos.pad > 0) {
                e->pos.pad--;
            }
            break;
        }

        e->timer = t;
        gte_ReadMac0SZ3SXY2(r, z, sxy);
        r >>= 16;

        if ((u32)(z - 1) < 0xF60) {
            x = (s16)sxy;
            y = sxy >> 16;
            if (x + r >= 0 && x - r < 0x181 && y + r >= 0 && y - r < 0x101) {
                flag = 0;

                switch (e->type) {
                case 1:
                    flag = 0x40;
                case 0:
                    o = &D_800BBD14_messageModel;
                    break;
                default:
                    o = &D_800BBD84_messageModel2;
                    break;
                }

                o->posX = e->pos.vx;
                o->posY = e->pos.vy;
                o->posZ = e->pos.vz;
                Matrix_FromDirXZ_80014824(&e->dir, o->boneMats);
                Model_PoseBones_800157A0(o, 1);
                Model_ProjectVerts_80016A80(o);
                Model_DrawWithClut_80017DB4(D_800EC410_game.ot, D_800E7DC0_projVerts, o, flag);
                Shadow_Draw_8001F624(&o->posX, e->pos.vy, 0x40, 0);
            }
        }
    }

    if (D_800BBD10_messageObjs.readState == 2 && MessageObj_IsReadDone_8007165C() == 1) {
        Player_EndFreeze_8007BCFC();
        MessageObj_FreeText_80071614();
        D_800EC410_game.freezeFlags = 0;
    }

    b = &D_800BBD10_messageObjs;
    if ((*(u32 *)&b->unk148 & 0xFFFF00) == 0x10100) {
        MessageWindow_SetText_8008E000(b->text);
        b->readState = 2;
    }
}
