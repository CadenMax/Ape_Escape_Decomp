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

typedef struct TEnt {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} TEnt;

typedef struct TTab {
    s32 count;
    TEnt ents[1];
} TTab;

typedef struct Event {
    u16 x;                              // text event x
    u16 y;                              // text event y
    u16 stringIdx;                      // index of the event's string (NewGadget_NthString_801361D8; read only by types 0 and 1)
    s8 type;                            // draw kind: 0 NewGadget_DrawText, 1 NewGadget_PrintBold, 2 NewGadget_DrawGadget
    s8 enabled;                         // 1 = drawn, 0 = skipped, negative ends the list
} Event;

typedef struct Sys {
    u8 pad0[0x128];
    u16 unk128;
} Sys;

extern TextCursor D_80138CE0_textCursor;
extern Obj D_80138D40_models[];
extern Event D_80138BBC_textEvents[];
extern u8 D_80138AEC_strings[];

extern void NewGadget_CopyVramTile_80137D48(s32);
extern void NewGadget_PlayXA_80138464(void);
extern u8 *NewGadget_NthString_801361D8(u8 *, s32);
extern void NewGadget_PrintBold_80137330(u8 *);
extern void NewGadget_DrawGadget_801380D4(void);
extern void NewGadget_DrawText_80137210(u8 *);
extern void NewGadget_AnimateTexture_801373A0(void);

void NewGadget_RunScript_801374CC(void) {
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
    s32 found;
    s32 cnt;
    TEnt *t;

    s = &D_80138CE0_textCursor;
    pc = s->pc;
    found = 0;
    if (s->counterFlags & 1) {
        v = s->counter;
        cnt = ((TTab *)s->counterLimits)->count;
        t = ((TTab *)s->counterLimits)->ents;
        if (v <= 0xFFFE) {
            v++;
        }
        for (i = 0; i < cnt; i++) {
            if (t[i].unk2 >= v) {
                found = 1;
            }
        }
        D_80138CE0_textCursor.counter = v;
        if (!found) {
            D_80138CE0_textCursor.counterFlags |= 2;
        }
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
                D_80138D40_models[n].posToX = *pc++;
                D_80138D40_models[n].posToY = *pc++;
                D_80138D40_models[n].posToZ = *pc++;
                D_80138D40_models[n].posSteps = *pc;
                break;
            case 17:
                pc++;
                D_80138CE0_textCursor.eye.vx = *pc++;
                D_80138CE0_textCursor.eye.vy = *pc++;
                D_80138CE0_textCursor.eye.vz = *pc;
                break;
            case 16:
                pc++;
                D_80138CE0_textCursor.target.vx = *pc++;
                D_80138CE0_textCursor.target.vy = *pc++;
                D_80138CE0_textCursor.target.vz = *pc;
                break;
            case 19:
                pc++;
                D_80138CE0_textCursor.eyeToX = *pc++;
                D_80138CE0_textCursor.eyeToY = *pc++;
                D_80138CE0_textCursor.eyeToZ = *pc++;
                D_80138CE0_textCursor.eyeSteps = *pc;
                break;
            case 18:
                pc++;
                D_80138CE0_textCursor.targetToX = *pc++;
                D_80138CE0_textCursor.targetToY = *pc++;
                D_80138CE0_textCursor.targetToZ = *pc++;
                D_80138CE0_textCursor.targetSteps = *pc;
                break;
            }
            break;
        case 0x80:
            n = op & 0x3F;
            if (n < 5) if (n >= 0) {
                pc++;
                D_80138D40_models[n].dirToX = *pc++;
                D_80138D40_models[n].dirToY = *pc++;
                D_80138D40_models[n].dirToZ = *pc++;
                D_80138D40_models[n].dirSteps = *pc;
            }
            break;
        case 0x0:
            n = op & 0x3F;
            if (n < 5) if (n >= 0) {
                pc++;
                D_80138D40_models[n].flags = *pc;
            }
            break;
        case 0x140:
            n = op & 0x3F;
            if (n < 5) if (n >= 0) {
                pc++;
                D_80138D40_models[n].loopAnim = *pc;
            }
            break;
        case 0x180:
            n = op & 0x3F;
            if (n < 5) if (n >= 0) {
                pc++;
                k = (s16)*pc;
                D_80138D40_models[n].anim = k;
                D_80138D40_models[n].animFrame = D_80138D40_models[n].anims[k].start;
                D_80138D40_models[n].loopAnim = k;
            }
            break;
        case 0x1C0:
            pc++;
            D_80138CE0_textCursor.wait = (s16)*pc;
            break;
        case 0x200:
            if (D_80138CE0_textCursor.wait != 0) {
                D_80138CE0_textCursor.wait--;
                goto done;
            }
            break;
        case 0xC0:
            pc++;
            D_80138BBC_textEvents[(s16)*pc].enabled = 1;
            break;
        case 0x100:
            pc++;
            D_80138BBC_textEvents[(s16)*pc].enabled = 0;
            break;
        case 0x240:
            D_80138CE0_textCursor.loopPc = pc + 1;
            break;
        case 0x280:
            pc = D_80138CE0_textCursor.loopPc;
            goto done;
        case 0x2C0:
            pc++;
            NewGadget_CopyVramTile_80137D48((s16)*pc++);
            continue;
        case 0x300:
            D_80138CE0_textCursor.counterFlags = 1;
            break;
        case 0x340:
            if (!(D_80138CE0_textCursor.counterFlags & 2)) {
                D_80138CE0_textCursor.wait--;
                goto done;
            }
            break;
        case 0x3C0:
            NewGadget_PlayXA_80138464();
            break;
        }
        pc++;
    }
done:
    D_80138CE0_textCursor.pc = pc;
    if (D_80138CE0_textCursor.unk48 != 7) {
        NewGadget_AnimateTexture_801373A0();
    }
    d = D_80138CE0_textCursor.eyeSteps;
    if (d > 0) {
        s32 dx, dy, dz;
        dx = (D_80138CE0_textCursor.eyeToX - D_80138CE0_textCursor.eye.vx) / d;
        dy = (D_80138CE0_textCursor.eyeToY - D_80138CE0_textCursor.eye.vy) / d;
        dz = (D_80138CE0_textCursor.eyeToZ - D_80138CE0_textCursor.eye.vz) / d;
        D_80138CE0_textCursor.eyeSteps = --d;
        D_80138CE0_textCursor.eye.vx += dx;
        D_80138CE0_textCursor.eye.vy += dy;
        D_80138CE0_textCursor.eye.vz += dz;
    }
    d = D_80138CE0_textCursor.targetSteps;
    if (d > 0) {
        s32 dx, dy, dz;
        dx = (D_80138CE0_textCursor.targetToX - D_80138CE0_textCursor.target.vx) / d;
        dy = (D_80138CE0_textCursor.targetToY - D_80138CE0_textCursor.target.vy) / d;
        dz = (D_80138CE0_textCursor.targetToZ - D_80138CE0_textCursor.target.vz) / d;
        D_80138CE0_textCursor.targetSteps = --d;
        D_80138CE0_textCursor.target.vx += dx;
        D_80138CE0_textCursor.target.vy += dy;
        D_80138CE0_textCursor.target.vz += dz;
    }
    // do/while(0): the extra loop depth swaps the registers of e and the cursor base (s1/s2); needed for the byte match
    do {
    for (e = D_80138BBC_textEvents; e->enabled >= 0; e++) {
        if ((u8)e->enabled == 0) {
            continue;
        }
        D_80138CE0_textCursor.x = e->x;
        D_80138CE0_textCursor.y = e->y;
        switch (e->type) {
        case 0:
            NewGadget_DrawText_80137210(NewGadget_NthString_801361D8(D_80138AEC_strings, e->stringIdx));
            break;
        case 1:
            NewGadget_PrintBold_80137330(NewGadget_NthString_801361D8(D_80138AEC_strings, e->stringIdx));
            break;
        case 2:
            NewGadget_DrawGadget_801380D4();
            break;
        }
    }
    } while (0);
}
