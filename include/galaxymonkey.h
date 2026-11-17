#ifndef GALAXYMONKEY_H
#define GALAXYMONKEY_H

#include "pad.h"

// Galaxy Monkey, the Time Station arcade shooter (KKIIDDZZ overlay bns.0C4800,
// loaded at 0x80136000). Only this overlay uses these globals; other overlays
// load their own code and data at the same addresses. Several fields are also
// reached through absolute aliases, which stay as they are:
// D_8013F424_spawnDir = playState.spawnDirX/Y as one word, D_8013F430_level = playState.level,
// D_8013F442_playMode = playState.mode, D_8013FC20_targetCentre = enemyTargets.centre,
// D_8013FC30_kills = enemyTargets.kills, D_8013FC48_playersPl = players.pl, D_8013FC55_pl0State = pl[0].state,
// D_8013FCAC_pl1Level = pl[1].level, D_8013FCD8_scorePopups = text.popups,
// D_8013FD36_powerUp0Kind = powerUps[0].kind, D_8013FD74_howToPointerState = howToPointer.state,
// D_8013FDD4_ship0PosX / D_8013FE48_ship1PosX = ships[0] / ships[1] posX.
// Evidence: docs/galaxy-monkey.md.

// One entry of a model's animation range table (GalaxyBody.ranges): the
// frames of animation `anim`. The update functions wrap animFrame from end to start.
typedef struct GalaxyAnimRange {
    u16 start;              // 0x0
    s16 end;                // 0x2
} GalaxyAnimRange;

// A ship, an enemy or an enemy template: 0x74 bytes, the object header of
// include/player.h (the names there match) plus two direction vectors.
// Model_Bind_80015AE0 binds the skinned models (ships, enemy types 1-3);
// GalaxyMonkey_BindStaticModel_801385F8 binds the static ones (types 4 and 5).
typedef struct GalaxyBody {
    u32 *model;             // 0x00 model header
    u8 pad04[0x10];         // 0x04 same bytes as the model slots SkinnedModel.bones/colours/prims/verts
                            //      (GalaxyMonkey_DrawModelFlash_8013A900, Model_Draw_80017CF4 get this object as its
                            //      model)
    MATRIX *boneMats;       // 0x14 MATRIX * per bone (Matrix_FromDirYAxis_80014AA4 writes the root)
    u32 *animData;          // 0x18 animation data
    u8 pad1C[8];            // 0x1C same bytes as the model slot SkinnedModel.rootTrans (Model_BuildBoneMats_80015524
                            //      gets this object as its model)
    s32 posX;               // 0x24 position; x -0x540..0x540 and y -0x400..0x400 for a ship
    s32 posY;               // 0x28
    s32 posZ;               // 0x2C depth: 0xA40 for enemies, 0x3D8 for a respawned ship
    s32 moveX;              // 0x30 enemy velocity, clamped to +-0x10 by types 1-3
    s32 moveY;              // 0x34
    s32 unk38;              // 0x38 player.h's moveZ slot; never read or written in this overlay; none in the
                            //      prototype either
    u8 pad3C[8];            // 0x3C the shared object layout's CollisionShape slot (dir); no access in retail or the
                            //      prototype
    s16 radius;             // 0x44 hit radius: GalaxyMonkey_CheckEnemyHits_8013A308; types 1-3 set it from their scale
    s16 pad46;              // 0x46 the shared object layout's CollisionShape slot (height); no access in retail or the
                            //      prototype
    s16 hits;               // 0x48 hit points (D_8013F188_enemyHitsAndRadius per type); type 1 grows as it drops
    u8 hit;                 // 0x4A set by a player shot (CheckEnemyHits); the white flash (DrawModelFlash) is drawn that same frame unless flashed
    u8 flashed;             // 0x4B the flash was drawn last frame
    u16 timer;              // 0x4C ship: invulnerable frames, the ship blinks while it runs
    u16 target;             // 0x4E enemy: index into D_8013FC18_enemyTargets.target
    s32 drawKind;           // 0x50 0 = skinned (Model_Draw_80017CF4), 1 = static (RoomModel_Draw_80017F1C)
    s32 power;              // 0x54 ship: 0 single shot, 1 twin, 2 3-way
    u8 pad58[4];            // 0x58 the shared object layout's CollisionShape slot (floorObj); no access in retail or
                            //      the prototype
    u16 animFrame;          // 0x5C
    u16 anim;               // 0x5E index into ranges
    SVECTOR dir;            // 0x60 facing direction (Matrix_FromDirYAxis_80014AA4); types 4 / 5 move by dir.vx / dir.vy >> 8
    SVECTOR up;             // 0x68 up vector; a ship tilts up.vx / up.vy with the stick
    GalaxyAnimRange *ranges; // 0x70 animation range table
} GalaxyBody;

// D_8013F458_enemies: 16 slots, 0x78 bytes each. GalaxyMonkey_SpawnEnemy_8013A7D4
// copies the type's template (D_8013FEA0_enemyTemplates[type]) into body.
typedef struct GalaxyEnemy {
    s32 type;               // 0x00 0 = free, else 1-5 (the update function and D_8013F19C_enemyAwards[type - 1])
    GalaxyBody body;        // 0x04
} GalaxyEnemy;

// A player's state, D_8013FC38_players.pl[i] (alias D_8013FC48_playersPl[i]), 0x38 bytes.
typedef struct GalaxyPlayer {
    PadRecv *recv;          // 0x00 libpad receive buffer (&D_800E5390_padBufs[i], GalaxyMonkey_ReadPads_801360F0)
    u8 actAlign[6];         // 0x04 DualShock actuator alignment (PadSetActAlign), 0xFF = unused
    u8 motor[2];            // 0x0A actuator values: small / large motor (GalaxyMonkey_Vibrate_8013E8AC)
    u8 padFlags;            // 0x0C GALAXY_PAD_* (GalaxyMonkey_SetupPadActuators_8013628C)
    u8 state;               // 0x0D GALAXY_PLAYER_STATE_* (3+ playing); joined when non-zero
    u8 flyIn;               // 0x0E fly-in phase (GalaxyMonkey_ShipFlyIn_8013B000): 0 slide to x 0, 1 turn and move to depth 0xA40
    u8 pad0F;               // 0x0F no access in retail or the prototype
    s8 stick[4];            // 0x10 right X, right Y, left X, left Y (GalaxyMonkey_ReadSticks_80138A24), scaled to 0..0x7F magnitude
    SVECTOR moveDir;        // 0x14 left stick direction
    SVECTOR aimDir;         // 0x1C right stick direction: the shot direction
    s16 moveMag;            // 0x24 left stick magnitude 0..0x7F
    s16 aimMag;             // 0x26 right stick magnitude; fires at >= 0x79
    u32 score;              // 0x28 capped at 99999999 by the HUD
    s32 level;              // 0x2C the level counter while playing (playState.level); x 1000 in the time-attack bonus
    s16 lives;              // 0x30 3 at start; x 10000 in the time-attack bonus
    s16 vibration;          // 0x32 vibration option (1P / 2P VIBRATION)
    s16 motorTime[2];       // 0x34 frames left on motor[0] / motor[1]
} GalaxyPlayer;

// D_8013FC38_players: the pad words and both players, 0x80 bytes (D_8013FCB8_stars follows).
typedef struct GalaxyPlayers {
    u32 held1;              // 0x00 port 1 buttons: ~((btn[0] << 8) | btn[1]) plus the left stick as d-pad (PAD_* bits)
    u32 changed1;           // 0x04 held1 ^ last frame's; held & changed = pressed this frame
    u32 held2;              // 0x08 port 2
    u32 changed2;           // 0x0C
    GalaxyPlayer pl[2];     // 0x10 alias D_8013FC48_playersPl
} GalaxyPlayers;

// One byte-code command of the wave script (D_8013F1C4_waveScript onward).
typedef struct GalaxyWaveCmd {
    u8 op;                  // 0x0
    u8 a;                   // 0x1
    s8 b;                   // 0x2
    s8 c;                   // 0x3
} GalaxyWaveCmd;

// D_8013F420_playState: the round state, 0x34 bytes (D_8013F458_enemies follows).
typedef struct GalaxyPlayState {
    GalaxyWaveCmd *pc;      // 0x00 wave script position (GalaxyMonkey_RunWaveScript_8013B570)
    s16 spawnDirX;          // 0x04 dir.vx / dir.vy given to new enemies (script b / c << 6; alias D_8013F424_spawnDir as a word)
    s16 spawnDirY;          // 0x06 0x1000 at reset
    s16 unk08;              // 0x08 set 0 by GalaxyMonkey_ResetWaveScript_8013B4F4; nothing reads it
    s16 unk0A;              // 0x0A no access in retail or the prototype
    s32 wait;               // 0x0C script wait counter
    s32 level;              // 0x10 level counter (alias D_8013F430_level): enemy slots level / 10 + 2, enemy shots level * 32 / 100
    u8 *text;               // 0x14 the "LEVEL nnn" string (D_8013EF20_strLevel000)
    s32 clock;              // 0x18 time-attack clock in frames, 9000 at start, -1 when out
    s32 delay;              // 0x1C frames before the script runs (300 at reset); the play loop tests 0xF0 / 0x78
    s16 paused;             // 0x20 set by START in the play loop, cleared by the pause menu
    s16 mode;               // 0x22 GALAXY_MODE_* (alias D_8013F442_playMode)
    s32 joined;             // 0x24 bit 0 player 1, bit 1 player 2 (GalaxyMonkey_JoinScreen_80136744)
    s32 hiScore;            // 0x28 the high score shown in the HUD (the current mode's)
    s32 hiNormal;           // 0x2C NORMAL PLAY high score (save word 1)
    s32 hiTimeAttack;       // 0x30 TIME ATTACK high score (save word 2)
} GalaxyPlayState;

// A shot: D_8013FD20_playerShots (24) and D_8013FD24_enemyShots (32) point to
// pools from GalaxyMonkey_AllocShots_80139484 (0x120 and 0x180 bytes).
typedef struct GalaxyShot {
    s16 x;                  // 0x0
    s16 y;                  // 0x2
    s16 z;                  // 0x4 0xA40
    u8 owner;               // 0x6 player shots: player + 1; enemy shots: always 1, never read
    u8 active;              // 0x7
    union {
        s32 w;              // copied as one word from the direction
        struct {
            s16 vx;
            s16 vy;
        } v;
    } vel;                  // 0x8 direction, 4.12; player shots move by vel >> 5, enemy shots by vel >> 8
} GalaxyShot;

// D_8013FD30_powerUps: 5 slots, 0xC bytes each (D_8013FD6C_edgeWarnings follows).
typedef struct GalaxyPowerUp {
    s16 x;                  // 0x0
    s16 y;                  // 0x2
    s16 z;                  // 0x4 0xA40 at spawn; never read
    s16 kind;               // 0x6 0 = free; only kind 1 exists (kill drop, how-to demo); collecting it raises the ship power (+500 at max)
    s16 vx;                 // 0x8
    s16 vy;                 // 0xA
} GalaxyPowerUp;

// A score popup: D_8013FCC0_text.popups (alias D_8013FCD8_scorePopups), 6 of them.
typedef struct GalaxyPopup {
    u8 *text;               // 0x0 D_8013F19C_enemyAwards[].str, or "500" (D_8013EF2C_str500) for a power-up at max power
    s16 x;                  // 0x4
    s16 y;                  // 0x6
    s16 timer;              // 0x8 0x3C at spawn
    s16 clut;               // 0xA the player's palette
} GalaxyPopup;

// D_8013FCC0_text: the text palette, the typewriter message and the score popups, 0x60 bytes.
typedef struct GalaxyText {
    u16 clut;               // 0x00 palette for GalaxyMonkey_DrawText_801383A8 / DrawSmallText (GalaxyMonkey_SetTextPalette_80138390)
    s32 unk04;              // 0x04 no access in retail or the prototype
    u8 *text;               // 0x08 message (GalaxyMonkey_ShowMessage_80138120)
    s16 x;                  // 0x0C
    s16 y;                  // 0x0E
    s16 time;               // 0x10 frames to type before erasing
    s16 frame;              // 0x12 characters shown = frame >> 3
    s16 state;              // 0x14 GALAXY_TEXT_*
    s16 msgClut;            // 0x16 clut at ShowMessage time
    GalaxyPopup popups[6];  // 0x18 alias D_8013FCD8_scorePopups
} GalaxyText;

// D_8013FC18_enemyTargets: what enemies home on, 0x20 bytes.
typedef struct GalaxyTargets {
    s32 *target[2];         // 0x00 &posX of a joined ship, else &centre (GalaxyMonkey_SetEnemyTargets_8013A70C)
    s32 centre[3];          // 0x08 (0, 0, 0xA40), alias D_8013FC20_targetCentre
    s32 unk14;              // 0x14 no access in retail or the prototype
    u32 kills;              // 0x18 enemies destroyed; the 1st, 9th, 17th... kill drops a power-up ((kills++ & 7) == 0)
    s32 unk1C;              // 0x1C no access in retail or the prototype
} GalaxyTargets;

// A background star: D_8013FCB8_stars points to 64 of them (GalaxyMonkey_InitStars_801378B4).
typedef struct GalaxyStar {
    s16 x;                  // 0x0 0..0x1FF
    s16 y;                  // 0x2 scrolls down by vy; respawns at the top past 0x100
    s16 vy;                 // 0x4 1..4
    u32 unk8;               // 0x8 0xFFFFFF at init, random | 0xFF00FF on respawn; written but never read
} GalaxyStar;

// D_8013FD80_bonusTally: the time-attack bonus count-up (GalaxyMonkey_BonusTally_8013DFC0), 0x14 bytes.
typedef struct GalaxyTally {
    s16 step;               // 0x00 frame counter; GalaxyMonkey_ResetBonusTally_8013DFB4 clears it
    s32 livesBonus1;             // 0x04 player 1 lives x 10000, counted into the score
    s32 levelBonus1;             // 0x08 player 1 level x 1000
    s32 livesBonus2;             // 0x0C player 2
    s32 levelBonus2;             // 0x10
} GalaxyTally;

// D_8013FD70_howToPointer: the how-to screen's pointer (GalaxyMonkey_HowToMovePointer_8013D07C), 0xC bytes.
typedef struct GalaxyPointer {
    s16 x;                  // 0x0 screen position, stepped 8 per frame toward the target
    s16 y;                  // 0x2
    s32 state;              // 0x4 0 hidden, 1 left stick, 2 right stick, 3 the power-up; the pointer ring draws while non-zero, the POWER UP label when 3
    union {
        s32 w;
        struct {
            s16 x;
            s16 y;
        } v;
    } powerUp;              // 0x8 state 3: the power-up's projected screen position (+2 in y)
} GalaxyPointer;

// GalaxyPointer.state 0, from the code: GalaxyMonkey_HowToDrawLabels_8013D228 draws the pointer (three line loops round
// its position) only when the state is not HIDDEN; the move / shoot labels and their lines are drawn either way (while
// the game frame is at most 0x680). HowToMovePointer writes HIDDEN for a state-0 call and when state 3's power-up slot
// is empty. States 1-3 stay numbers (each only the target it steps toward).
#define GALAXY_POINTER_HIDDEN 0

// D_8013FD98_gameOverState (GalaxyMonkey_GameOver_8013E754), 8 bytes.
typedef struct GalaxyGameOver {
    s16 timer;              // 0x0 frames since game over: "GAME OVER" slides in
    s16 unk2;               // 0x2 set 0 by GalaxyMonkey_ResetGameOver_8013E738; nothing reads it
    s32 loopHandle;         // 0x4 handle of the looped SE 0x50 from Sound_PlayLooped_800879B8 (GalaxyMonkey_GameOver_8013E754), -1 = none;
                                //     seen in game: 2 through the whole game-over screen, never the SE id
} GalaxyGameOver;

// GalaxyPlayer.state, from the code: 1 runs GalaxyMonkey_RespawnShip_8013AEA4 then falls into 2, which runs
// GalaxyMonkey_ShipFlyIn_8013B000; RespawnShip sets 2 and the fly-in sets 3 at its end, and `state >= 3` is the
// playing branch (galaxy_monkey.c). Both functions were checked in the game.
#define GALAXY_PLAYER_STATE_RESPAWN 1
#define GALAXY_PLAYER_STATE_FLY_IN 2
#define GALAXY_PLAYER_STATE_PLAYING 3

// Seen in RAM in Galaxy Monkey run from its title screen with the emulator's pad 1 set to an analog pad (the game reads
// only analog pads) and pad 2 empty, button presses only (no RAM write); the game updates once per VSync here.
// GalaxyPlayer.state OUT: player 2 read OUT on every row and the join screen drew "PRESS START BUTTON" under 2P only
// (seen in game); player 1 read OUT until START on the title's NORMAL PLAY row (then RESPAWN) and again from the row
// after the mode first read EXIT (below). From the code every reader takes OUT as "not in the game": the join text, the
// ship update (skipped) and the enemies' targets; GalaxyMonkey_RespawnShip_8013AEA4 writes it when no life is left, and
// the time-attack clock's end writes it on both players after giving each joined one a life.
#define GALAXY_PLAYER_STATE_OUT 0
// GalaxyPlayState.mode: the title menu writes NORMAL or TIME_ATTACK while its cursor rests on the "NORMAL PLAY" / "3
// MINUTE TIME ATTACK" row (from the code; each row drawn bright in the shot while the mode read that value, seen in
// game); HOWTO when the title ran the how-to demo after 601 frames with no new button press (from the code; labels
// "LEFT STICK MOVE" / "RIGHT STICK SHOOT" in the shot, player 1 PLAYING); EXIT for 2 VSyncs from the row after the
// pause menu's EXIT was confirmed, then the title's NORMAL again. From the code: four of the five enemy updates draw
// their enemies at another scale in HOWTO, and each runs its moving, aiming or shooting only outside it, and the ship
// update clamps the ship's position only outside it; the join screen shows NORMAL's high score in NORMAL and
// TIME_ATTACK's otherwise, and after a game the main loop keeps the high score for NORMAL or TIME_ATTACK; no reader
// compares EXIT.
#define GALAXY_MODE_HOWTO 1
#define GALAXY_MODE_NORMAL 2
#define GALAXY_MODE_TIME_ATTACK 3
#define GALAXY_MODE_EXIT 4
// GalaxyPlayer.padFlags, from the code: MAIN_MODE_SET once libpad accepted PadSetMainMode (analog), ACT_ALIGNED once it
// accepted PadSetActAlign; GalaxyMonkey_PollPadState_801364EC sets the pad up again until both are set. Seen in RAM:
// both set on every row for pad 1 already from the first row (the saved scene's value, also with the emulator's digital
// pad, whose presses were not read), 0 for the empty port 2; no set-up was seen, so the bits rest on the code.
#define GALAXY_PAD_MAIN_MODE_SET 0x1
#define GALAXY_PAD_ACT_ALIGNED 0x2
// GalaxyText.state, the typewriter message: OFF from the play loop's start until "READY", which was TYPING for 100
// VSyncs (frame 1 to 100, one character per 8) and ERASING from the row frame passed its time (100); "GO!" replaced it
// 20 VSyncs later; one message ran ERASING until frame fell to -3 and the state read OFF (seen in RAM; ERASING takes 4
// off frame per update, from the code). The "READY" and "GO!" texts shown typed in the shots (seen in game).
#define GALAXY_TEXT_OFF 0
#define GALAXY_TEXT_TYPING 1
#define GALAXY_TEXT_ERASING (-1)

#endif
