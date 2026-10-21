#include "ctx.h"
#include "pad.h"
#include "game.h"

typedef struct { u8 unk0; u8 firstRoom; } StructPair; // index into the era table's roomIds of the level's first room: LevelSelect_Update enters it (game.room = roomIds[firstRoom])
typedef struct { StructPair pairs[4]; u8 pad; } StructA;
typedef struct { s16 pad[150]; s16 roomIds[24]; } StructB;

typedef struct {
    u8 unk_00[0x4078];
} Obj4078;

typedef struct {
    s16 x, y;
    u16 clut, tpage;
    void *ot;
} TextState;


typedef struct {
    u8 tag[3];
    u8 len;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 r1, g1, b1, p1;
    s16 x1, y1;
    u8 r2, g2, b2, p2;
    s16 x2, y2;
    u8 r3, g3, b3, p3;
    s16 x3, y3;
} PolyG4;

extern s32 D_80139BBC_menuState;
extern s32 D_80139BA4_selEra;
extern s32 D_80139BA8_selRoom;
extern s32 D_80139BAC_selStage;
extern s32 D_80139BB4_slideX;
extern s32 D_80139BB8_slidePhase;
extern s32 D_80139BC0_statusBlinkTimer;
extern u8 D_80139BC4_cursorFlash;
extern s32 D_80139BC8_lastRoom;
extern Pad D_800E53E0_pad;
extern u32 D_800E5548_padRepeat;
extern StructB D_80138A00_eraTable[];
extern StructA D_801398F4_eraStages[];
extern s8 D_80139958_stageNameIndex[][4];
extern u8 D_801389E8_debugTitle[];
extern u8 D_801389F8_strFmtS[];
extern u8 D_80139B08_eraTitles[];
extern TextState D_80139CD0_textCursor;
extern Game D_800EC410_game;

extern void Sound_StopAndUnload_800870A8(s32);
extern void Sound_PlaySE_800878D0(s32);
extern void DebugText_SetPos_8008C4A0(s32, s32);
extern void DebugText_Printf_8008C7D0();
extern s32 Load_Poll_800116C0(void);
extern u8 *LevelSelect_NthString_801387D8(u8 *, s32);
extern s32 LevelSelect_TextWidth_80138808(u8 *);
extern void LevelSelect_DrawText_801386DC(u8 *);
extern s32 LevelSelect_EntryKind_80097798(s32, s32);
extern s32 LevelSelect_IsUnlocked_801382B4(s32, s32);

#define addPrimX(ot, prim) ({ void *_o = (ot); u32 _t = getaddr24(_o); setaddr24m(_o, (u32)(prim) << 8); setaddr24(prim, _t); })
#define PAD (D_800E53E0_pad.changed & D_800E53E0_pad.held)

// D_80138A00_eraTable: 11 records of 0x15C bytes. From the data: char name[12]
// ("MESOZOIC", "CENOZOIC", ... "ETC"), then char rooms[24][12] (internal room
// names such as "JUNGLE1"), then s16 roomIds[24] at +0x12C, ended by -2.
// D_801398F4_eraStages: per era, byte 0 = number of levels, then {first room, room count}
// per level; pairs[k].firstRoom below is level k's first room.

// Per-frame input and state step of the level select, called by the module's
// main loop (LevelSelect_Main_8013606C). Returns 0 to keep running, or a negative
// code that LevelSelect_Main_8013606C turns into the next game mode.
//
// D_80139BBC_menuState:
//   0  debug era picker: "SELECT MENU" and the 11 era codes printed in a 3x4
//      grid; d-pad moves, Start picks, L2+R2 exits (-1).
//   1  returns -2 once main's Load_Poll_800116C0 goes negative.
//      Nothing in this module sets 0 or 1: LevelSelect_Main_8013606C starts in state 3.
//   3  the level select: draws the era title (eras 0-9), then Triangle/Square back out
//      (-7), Circle/Cross pick the level (Start only when LevelSelect_EntryKind_80097798
//      returns 3, Time Attack, and the room is not 0x57), Left/Right step between
//      levels and past the ends change era, L1/R1 change era.
// Buttons use the standard PS1 pad bits (0x10 Triangle, 0x20 Circle, 0x40 Cross,
// 0x80 Square, 0x800 Start, 0x1000 Up, 0x2000 Right, 0x4000 Down, 0x8000 Left,
// 1 L2, 2 R2, 4 L1, 8 R1). D_800E5548_padRepeat is Pad.repeat: newly pressed plus d-pad auto-repeat.
// Menu sounds: Sound_PlaySE 0 = cursor move, 2 = debug pick, 3 = confirm,
// 1 = back, 0xB = era change. D_80139BB8_slidePhase / D_80139BB4_slideX drive the sideways
// slide when the era changes (LevelSelect_Main_8013606C animates it).
s32 LevelSelect_Update_8013792C(void) {
    u32 pad;
    s32 i;
    s32 t;
    s32 r;
    u8 *s;
    s32 idx;
    s32 u;
    Obj4078 *ot;
    Game *gc;

    switch (D_80139BBC_menuState) {
    case 0:
        if ((PAD & 3) == 3) {
            Sound_StopAndUnload_800870A8(0);
            return -1;
        }

        if (PAD & 0x800) {
            Sound_PlaySE_800878D0(2);

            if (D_80139BA4_selEra < 0xB) {
                D_80139BBC_menuState = 3;
                D_80139BA8_selRoom = 0;
                D_80139BC8_lastRoom = 0;

                while (1) { // lastRoom ends on the era's last roomIds index; nothing reads it afterwards

                    if (D_80138A00_eraTable[D_80139BA4_selEra].roomIds[D_80139BC8_lastRoom] == -2) {
                        D_80139BC8_lastRoom--;
                        break;
                    }

                    D_80139BC8_lastRoom++;
                }
            }
        } else if (PAD & 0x4000) {
            Sound_PlaySE_800878D0(0);
            D_80139BC4_cursorFlash = 8;
            D_80139BA4_selEra += 3;
            if (D_80139BA4_selEra >= 0xB) {
                D_80139BA4_selEra %= 3;
            }
        } else if (PAD & 0x1000) {
            Sound_PlaySE_800878D0(0);
            D_80139BC4_cursorFlash = 8;
            D_80139BA4_selEra -= 3;
            if (D_80139BA4_selEra < 0) {
                D_80139BA4_selEra = (D_80139BA4_selEra + 3) % 3 + 9;
                if (D_80139BA4_selEra >= 0xB) {
                    D_80139BA4_selEra = (D_80139BA4_selEra - 9) + 6;
                }
            }
        } else if (PAD & 0x8004) {
            Sound_PlaySE_800878D0(0);
            D_80139BC4_cursorFlash = 8;
            D_80139BA4_selEra = (D_80139BA4_selEra / 3) * 3 + (D_80139BA4_selEra + 2) % 3;
            if (D_80139BA4_selEra >= 0xB) {
                D_80139BA4_selEra = 0xA;
            }
        } else if (PAD & 0x2008) {
            Sound_PlaySE_800878D0(0);
            D_80139BC4_cursorFlash = 8;
            D_80139BA4_selEra = (D_80139BA4_selEra / 3) * 3 + (D_80139BA4_selEra + 4) % 3;
            if (D_80139BA4_selEra >= 0xB) {
                D_80139BA4_selEra = 0xA;
            }
        }
draw:
        DebugText_SetPos_8008C4A0(0x82, 0xA);
        DebugText_Printf_8008C7D0(D_801389E8_debugTitle);

        for (i = 0; i < 0xB; i++) {
            if (i == D_80139BA4_selEra) {
                t = 5 - D_80139BC4_cursorFlash;
            } else {
                t = 0;
            }

            // u is never read; the assignment in the argument is needed for the byte match
            DebugText_SetPos_8008C4A0((i % 3) * 80 + (u = t / 2 + 0x82), (i / 3) * 15 + 0x1C);
            DebugText_Printf_8008C7D0(D_801389F8_strFmtS, &D_80138A00_eraTable[i]);
        }

        ((PolyG4 *)D_800EC410_game.prim)->len = 8;
        ((PolyG4 *)D_800EC410_game.prim)->code = 0x38;
        ((PolyG4 *)D_800EC410_game.prim)->code |= 2;
        ((PolyG4 *)D_800EC410_game.prim)->x0 = (D_80139BA4_selEra % 3) * 80 + 0x7C;
        ((PolyG4 *)D_800EC410_game.prim)->y0 = (D_80139BA4_selEra / 3) * 15 + 0x1E;
        ((PolyG4 *)D_800EC410_game.prim)->x1 = (D_80139BA4_selEra % 3) * 80 + 0xBA;
        ((PolyG4 *)D_800EC410_game.prim)->y1 = (D_80139BA4_selEra / 3) * 15 + 0x1E;
        ((PolyG4 *)D_800EC410_game.prim)->x2 = (D_80139BA4_selEra % 3) * 80 + 0x7C;
        ((PolyG4 *)D_800EC410_game.prim)->y2 = (D_80139BA4_selEra / 3) * 15 + 0x25;
        ((PolyG4 *)D_800EC410_game.prim)->x3 = (D_80139BA4_selEra % 3) * 80 + 0xBA;
        ((PolyG4 *)D_800EC410_game.prim)->y3 = (D_80139BA4_selEra / 3) * 15 + 0x25;
        ((PolyG4 *)D_800EC410_game.prim)->r0 = 0xF5;
        ((PolyG4 *)D_800EC410_game.prim)->g0 = 0xDC;
        ((PolyG4 *)D_800EC410_game.prim)->b0 = 0xC8;
        ((PolyG4 *)D_800EC410_game.prim)->r1 = 0xE6;
        ((PolyG4 *)D_800EC410_game.prim)->g1 = 0x46;
        ((PolyG4 *)D_800EC410_game.prim)->b1 = 0x28;
        ((PolyG4 *)D_800EC410_game.prim)->r2 = 0xC4;
        ((PolyG4 *)D_800EC410_game.prim)->g2 = 0x46;
        ((PolyG4 *)D_800EC410_game.prim)->b2 = 0x3C;
        ((PolyG4 *)D_800EC410_game.prim)->r3 = 0x5F;
        ((PolyG4 *)D_800EC410_game.prim)->g3 = 0xA;
        ((PolyG4 *)D_800EC410_game.prim)->b3 = 8;
        addPrimX(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, D_800EC410_game.prim);
        D_800EC410_game.prim = (u8 *)D_800EC410_game.prim + 0x24;
        D_80139BC4_cursorFlash >>= 1;
        break;
    case 1:
        if (Load_Poll_800116C0() < 0) {
            return -2;
        }
        break;
    case 3:
        if (D_80139BA4_selEra < 0xA) {
            s = LevelSelect_NthString_801387D8(D_80139B08_eraTitles, D_80139BA4_selEra);
            D_80139CD0_textCursor.x = 0xC0 - LevelSelect_TextWidth_80138808(s) / 2;
            D_80139CD0_textCursor.y = 0x2B;
            D_80139CD0_textCursor.clut = 0x3FA3;
            D_80139CD0_textCursor.ot = D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
            LevelSelect_DrawText_801386DC(s);
        }

        if (D_80139BB8_slidePhase != 0) {
            break;
        }

        switch (D_800E5548_padRepeat) {
        case 0x80:
        case 0x10:
            Sound_StopAndUnload_800870A8(1);
            Sound_PlaySE_800878D0(1);
            return -7;
        case 0x20:
        case 0x40:
        case 0x800:
            if (D_80139958_stageNameIndex[D_80139BA4_selEra][D_80139BAC_selStage] == -1) {
                break;
            }

            idx = D_801398F4_eraStages[D_80139BA4_selEra].pairs[D_80139BAC_selStage].firstRoom;
            // room id of the chosen level's first room
            D_800EC410_game.room = D_80138A00_eraTable[D_80139BA4_selEra].roomIds[idx];
            D_80139BA8_selRoom = idx; // an index into roomIds, not a room id; never read
            r = LevelSelect_EntryKind_80097798(D_80138A00_eraTable[D_80139BA4_selEra].roomIds[idx], D_800E53E0_pad.repeat);

            if (D_800E53E0_pad.repeat == 0x800) {
                if (r != 3) {
                    break;
                }

                if (D_800EC410_game.room == 0x57) {
                    break;
                }
            }

            Sound_StopAndUnload_800870A8(1);
            Sound_PlaySE_800878D0(3);
            // remembered cursor: LevelSelect_Main_8013606C restores it from the same
            // address (0x800F46E4 / 0x800F46E5) the next time it opens
            D_800EC410_game.selEra = D_80139BA4_selEra;
            D_800EC410_game.selStage = D_80139BAC_selStage;
            // kind 1 -> -4 (mode 0xA, the briefing; seen in the running game for Circle,
            // ledger LevelSelect_EntryKind), kind 3 -> -8 (mode 0x12, the Time Attack
            // briefing); both load bns.021800 (seen in PCSX-Redux, in-game tests round 14)
            if (r == 0) {
                return -3;
            }

            if (r == 2) {
                return -6;
            }

            if (r == 3) {
                return -8;
            }

            return -4;
        case 0x2000:
            if (D_801398F4_eraStages[D_80139BA4_selEra].pairs[0].unk0 > D_80139BAC_selStage + 1 && LevelSelect_IsUnlocked_801382B4(D_80139BA4_selEra, D_80139BAC_selStage + 1) != 0) {
                D_80139BC0_statusBlinkTimer = 0;
                D_80139BAC_selStage++;
                Sound_PlaySE_800878D0(0);
                break;
            }

            if (D_80139BA4_selEra < 9 && LevelSelect_IsUnlocked_801382B4(D_80139BA4_selEra + 1, 0) != 0) {
                D_80139BB8_slidePhase = -1;
                D_80139BB4_slideX = 0;
                D_80139BC0_statusBlinkTimer = 0;
                Sound_PlaySE_800878D0(0xB);
            }
            break;
        case 0x8000:
            if (D_80139BAC_selStage > 0) {
                D_80139BAC_selStage--;
                D_80139BC0_statusBlinkTimer = 0;
                Sound_PlaySE_800878D0(0);
            } else if (D_80139BA4_selEra != 0) {
                D_80139BB4_slideX = 0;
                D_80139BB8_slidePhase = 1;
                D_80139BC0_statusBlinkTimer = 0;
                Sound_PlaySE_800878D0(0xB);
            }
            break;
        case 4:
            if (D_80139BA4_selEra != 0) {
                D_80139BB4_slideX = 0;
                D_80139BB8_slidePhase = 1;
                D_80139BC0_statusBlinkTimer = 0;
                Sound_PlaySE_800878D0(0xB);
            }
            break;
        case 8:
            if (D_80139BA4_selEra < 9 && LevelSelect_IsUnlocked_801382B4(D_80139BA4_selEra + 1, 0) != 0) {
                D_80139BB8_slidePhase = -1;
                D_80139BB4_slideX = 0;
                D_80139BC0_statusBlinkTimer = 0;
                Sound_PlaySE_800878D0(0xB);
            }
            break;
        case 0x100:
        case 0x1000:
        case 0x4000:
            break;
        }
        break;
    }

    return 0;
}
