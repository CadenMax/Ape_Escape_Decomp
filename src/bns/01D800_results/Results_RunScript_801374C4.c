#include "ctx.h"
#include "textcursor.h"

typedef struct Entry {
    u16 start;                          // first frame of the animation
    u16 unk2;
} Entry;

typedef struct Obj {
    u8 pad0[0x5C];
    u16 animFrame;                      // current animation frame
    s16 anim;                           // current animation (index into anims)
    u8 pad60[0x70 - 0x60];
    u16 loopAnim;                       // animation started when the current one passes its end
    u16 flags;                          // bit 0 = active
    Entry *anims;                       // {start, end} per animation
    u16 dirToX;                         // facing lerp destination x
    u16 dirToY;                         // facing lerp destination y
    u16 dirToZ;                         // facing lerp destination z
    u16 dirSteps;                       // frames left in the facing lerp
    u16 posToX;                         // position lerp destination x
    u16 posToY;                         // position lerp destination y
    u16 posToZ;                         // position lerp destination z
    u16 posSteps;                       // frames left in the position lerp
} Obj;

typedef struct Event {
    u16 x;                              // text event x
    u16 y;                              // text event y
    u16 stringIdx;                      // index of the event's string (Results_NthString_801361D8(D_80139980_strings, n); read only by types 0, 1 and 4)
    s8 type;                            // draw kind: 0 Results_DrawText (scale 0x20), 1 Results_PrintAtCursor, 2 Results_DrawMonkeyIcons, 3 Results_DrawBanner, 4 Results_DrawText (scale 0x10), 5 Results_DrawTimeAttack / Results_DrawRaceReward
    s8 enabled;                         // 1 = drawn, 0 = skipped, negative ends the list
} Event;

typedef struct Sys {
    u8 pad0[0x128];
    u16 gameMode;                       // Game.gameMode seen through the +0x8000 alias
} Sys;

extern TextCursor D_80139B70_textCursor;
extern Obj D_80139BD0_models[];
extern Event D_801399B0_textEvents[];
extern u8 D_80139980_strings[];
extern Sys D_800F4410_gameHi;

extern void Results_CopyVramTile_80137D1C(s32);
extern void Results_PlayXA_80138660(void);
extern u8 *Results_NthString_801361D8(u8 *, s32);
extern void Results_PrintAtCursor_801373F4(u8 *);
extern void Results_DrawMonkeyIcons_80137DC0(void);
extern void Results_DrawBanner_80138368(void);
extern void Results_DrawText_801372CC(u8 *);
extern void Results_DrawRaceReward_801393F0(void);
extern void Results_DrawTimeAttack_8013849C(void);

// Runs the u16 results script until the 0x3FC0 end op or an op that waits (0x200 wait, 0x380 counter wait, 0x280 loop jump), steps the eye/target lerps, then draws every enabled text event.
void Results_RunScript_801374C4(void) {
    TextCursor *s;
    u16 *pc;
    u16 op;
    s16 n;
    s32 k;
    s32 d;
    s32 dx;
    s32 dy;
    s32 dz;
    s32 i;
    s32 v;
    Event *e;

    s = &D_80139B70_textCursor;
    pc = s->pc;
    if (s->counterFlags & 1) {
        v = s->counter;
        if (v < 0xFFFF) {
            v++;
        }
        s->counter = v;
        s->counterFlags |= 2;
    }
    while ((s16)*pc != 0x3FC0) {
        op = *pc;
        switch (op & 0x3FC0) {
        case 0x40:
            n = op & 0x3F;
            switch (n) {
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
                pc++;
                D_80139BD0_models[n].posToX = *pc++;
                D_80139BD0_models[n].posToY = *pc++;
                D_80139BD0_models[n].posToZ = *pc++;
                D_80139BD0_models[n].posSteps = *pc;
                break;
            case 17:
                pc++;
                D_80139B70_textCursor.eye.vx = *pc++;
                D_80139B70_textCursor.eye.vy = *pc++;
                D_80139B70_textCursor.eye.vz = *pc;
                break;
            case 16:
                pc++;
                D_80139B70_textCursor.target.vx = *pc++;
                D_80139B70_textCursor.target.vy = *pc++;
                D_80139B70_textCursor.target.vz = *pc;
                break;
            case 19:
                pc++;
                D_80139B70_textCursor.eyeToX = *pc++;
                D_80139B70_textCursor.eyeToY = *pc++;
                D_80139B70_textCursor.eyeToZ = *pc++;
                D_80139B70_textCursor.eyeSteps = *pc;
                break;
            case 18:
                pc++;
                D_80139B70_textCursor.targetToX = *pc++;
                D_80139B70_textCursor.targetToY = *pc++;
                D_80139B70_textCursor.targetToZ = *pc++;
                D_80139B70_textCursor.targetSteps = *pc;
                break;
            }
            break;
        case 0x80:
            n = op & 0x3F;
            if (n < 5) if (n >= 0) {
                pc++;
                D_80139BD0_models[n].dirToX = *pc++;
                D_80139BD0_models[n].dirToY = *pc++;
                D_80139BD0_models[n].dirToZ = *pc++;
                D_80139BD0_models[n].dirSteps = *pc;
            }
            break;
        case 0x0:
            n = op & 0x3F;
            if (n < 5) if (n >= 0) {
                pc++;
                D_80139BD0_models[n].flags = *pc;
            }
            break;
        case 0x140:
            n = op & 0x3F;
            if (n < 5) if (n >= 0) {
                pc++;
                D_80139BD0_models[n].loopAnim = *pc;
            }
            break;
        case 0x400:
            n = op & 0x3F;
            if (n < 5) if (n >= 0) {
                D_80139BD0_models[n].loopAnim = (u16)D_80139B70_textCursor.resultLoopAnim;
            }
            break;
        case 0x180:
            n = op & 0x3F;
            if (n < 5) if (n >= 0) {
                pc++;
                k = (s16)*pc;
                D_80139BD0_models[n].anim = k;
                D_80139BD0_models[n].animFrame = D_80139BD0_models[n].anims[k].start;
                D_80139BD0_models[n].loopAnim = k;
            }
            break;
        case 0x1C0:
            pc++;
            D_80139B70_textCursor.wait = (s16)*pc;
            break;
        case 0x200:
            if (D_80139B70_textCursor.wait != 0) {
                D_80139B70_textCursor.wait--;
                goto done;
            }
            break;
        case 0x380:
            if ((u32)D_80139B70_textCursor.counter < (s16)pc[1]) {
                goto done;
            }
            pc++;
            break;
        case 0xC0:
            pc++;
            D_801399B0_textEvents[(s16)*pc].enabled = 1;
            break;
        case 0x240:
            D_80139B70_textCursor.loopPc = pc + 1;
            break;
        case 0x280:
            pc = D_80139B70_textCursor.loopPc;
            goto done;
        case 0x2C0:
            pc++;
            Results_CopyVramTile_80137D1C((s16)*pc++);
            continue;
        case 0x3C0:
            pc++;
            Results_PlayXA_80138660();
            continue;
        case 0x300:
            D_80139B70_textCursor.counterFlags = 1;
            break;
        }
        pc++;
    }
done:
    D_80139B70_textCursor.pc = pc;
    d = D_80139B70_textCursor.eyeSteps;
    if (d > 0) {
        s32 dx, dy, dz;
        dx = (D_80139B70_textCursor.eyeToX - D_80139B70_textCursor.eye.vx) / d;
        dy = (D_80139B70_textCursor.eyeToY - D_80139B70_textCursor.eye.vy) / d;
        dz = (D_80139B70_textCursor.eyeToZ - D_80139B70_textCursor.eye.vz) / d;
        D_80139B70_textCursor.eyeSteps = --d;
        D_80139B70_textCursor.eye.vx += dx;
        D_80139B70_textCursor.eye.vy += dy;
        D_80139B70_textCursor.eye.vz += dz;
    }
    d = D_80139B70_textCursor.targetSteps;
    if (d > 0) {
        s32 dx, dy, dz;
        dx = (D_80139B70_textCursor.targetToX - D_80139B70_textCursor.target.vx) / d;
        dy = (D_80139B70_textCursor.targetToY - D_80139B70_textCursor.target.vy) / d;
        dz = (D_80139B70_textCursor.targetToZ - D_80139B70_textCursor.target.vz) / d;
        D_80139B70_textCursor.targetSteps = --d;
        D_80139B70_textCursor.target.vx += dx;
        D_80139B70_textCursor.target.vy += dy;
        D_80139B70_textCursor.target.vz += dz;
    }
    for (e = D_801399B0_textEvents; e->enabled >= 0; e++) {
        if ((u8)e->enabled == 0) {
            continue;
        }
        D_80139B70_textCursor.x = e->x;
        D_80139B70_textCursor.y = e->y;
        switch (e->type) {
        case 0:
            D_80139B70_textCursor.scale = 0x20;
            Results_DrawText_801372CC(Results_NthString_801361D8(D_80139980_strings, e->stringIdx));
            break;
        case 1:
            Results_PrintAtCursor_801373F4(Results_NthString_801361D8(D_80139980_strings, e->stringIdx));
            break;
        case 2:
            Results_DrawMonkeyIcons_80137DC0();
            break;
        case 3:
            Results_DrawBanner_80138368();
            break;
        case 4:
            D_80139B70_textCursor.scale = 0x10;
            Results_DrawText_801372CC(Results_NthString_801361D8(D_80139980_strings, e->stringIdx));
            break;
        case 5:
            if (D_800F4410_gameHi.gameMode == 0x19) {
                Results_DrawRaceReward_801393F0();
            } else {
                Results_DrawTimeAttack_8013849C();
            }
            break;
        }
    }
}
