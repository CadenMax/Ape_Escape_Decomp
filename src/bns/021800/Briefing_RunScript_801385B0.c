#include "ctx.h"
#include "textcursor.h"
#include "game.h"

typedef struct Entry {
    u16 unk0;
    u16 unk2;
} Entry;

typedef struct Obj {
    u8 pad0[0x5C];
    u16 unk5C;
    s16 unk5E;
    u8 pad60[0x70 - 0x60];
    u16 unk70;
    u16 unk72;
    Entry *unk74;
    u16 unk78;
    u16 unk7A;
    u16 unk7C;
    u16 unk7E;
    u16 unk80;
    u16 unk82;
    u16 unk84;
    u16 unk86;
} Obj;

typedef struct Event {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    s8 unk6;
    s8 unk7;
} Event;

typedef struct Sys {
    u8 pad0[0x12E];
    u16 unk12E;
} Sys;

extern TextCursor D_8013B9D8_textCursor;
extern Obj D_8013B730_models[];
extern Event D_8013AF24_textEvents[];
extern Sys D_800F4410_gameHi;
extern Game D_800EC410_game;

extern s32 Room_Kind_80010CA4(s32);
extern void Cd_PlayXA_80011F6C(s32);
extern void Briefing_DrawStageInfo_80139248(void);
extern void Briefing_DrawBanner_80139508(void);
extern void Sound_PlaySE_800878D0(s32);

// Runs the u16 briefing script, steps the eye/target lerps, then draws the enabled events.
void Briefing_RunScript_801385B0(void) {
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
    s32 w;
    s32 m;

    s = &D_8013B9D8_textCursor;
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
                D_8013B730_models[n].unk80 = *pc++;
                D_8013B730_models[n].unk82 = *pc++;
                D_8013B730_models[n].unk84 = *pc++;
                D_8013B730_models[n].unk86 = *pc;
                break;
            case 17:
                pc++;
                D_8013B9D8_textCursor.eye.vx = *pc++;
                D_8013B9D8_textCursor.eye.vy = *pc++;
                D_8013B9D8_textCursor.eye.vz = *pc;
                break;
            case 16:
                pc++;
                D_8013B9D8_textCursor.target.vx = *pc++;
                D_8013B9D8_textCursor.target.vy = *pc++;
                D_8013B9D8_textCursor.target.vz = *pc;
                break;
            case 19:
                pc++;
                D_8013B9D8_textCursor.eyeToX = *pc++;
                D_8013B9D8_textCursor.eyeToY = *pc++;
                D_8013B9D8_textCursor.eyeToZ = *pc++;
                D_8013B9D8_textCursor.eyeSteps = *pc;
                break;
            case 18:
                pc++;
                D_8013B9D8_textCursor.targetToX = *pc++;
                D_8013B9D8_textCursor.targetToY = *pc++;
                D_8013B9D8_textCursor.targetToZ = *pc++;
                D_8013B9D8_textCursor.targetSteps = *pc;
                break;
            }
            break;
        case 0x80:
            n = op & 0x3F;
            if (n < 5) if (n >= 0) {
                pc++;
                D_8013B730_models[n].unk78 = *pc++;
                D_8013B730_models[n].unk7A = *pc++;
                D_8013B730_models[n].unk7C = *pc++;
                D_8013B730_models[n].unk7E = *pc;
            }
            break;
        case 0x0:
            n = op & 0x3F;
            if (n < 5) if (n >= 0) {
                pc++;
                D_8013B730_models[n].unk72 = *pc;
            }
            break;
        case 0x140:
            n = op & 0x3F;
            if (n < 5) if (n >= 0) {
                pc++;
                D_8013B730_models[n].unk70 = *pc;
            }
            break;
        case 0x180:
            n = op & 0x3F;
            if (n < 5) if (n >= 0) {
                pc++;
                k = (s16)*pc;
                D_8013B730_models[n].unk5E = k;
                D_8013B730_models[n].unk5C = D_8013B730_models[n].unk74[k].unk0;
                D_8013B730_models[n].unk70 = k;
            }
            break;
        case 0x1C0:
            pc++;
            D_8013B9D8_textCursor.wait = (s16)*pc;
            break;
        case 0x200:
            if (D_8013B9D8_textCursor.wait != 0) {
                D_8013B9D8_textCursor.wait--;
                goto done;
            }
            break;
        case 0xC0:
            pc++;
            D_8013AF24_textEvents[(s16)*pc].unk7 = 1;
            break;
        case 0x240:
            D_8013B9D8_textCursor.loopPc = pc + 1;
            break;
        case 0x280:
            pc = D_8013B9D8_textCursor.loopPc;
            goto done;
        case 0x300:
            D_8013B9D8_textCursor.counterFlags = 1;
            break;
        case 0x340:
            if (!(D_8013B9D8_textCursor.counterFlags & 2)) {
                D_8013B9D8_textCursor.wait--;
                goto done;
            }
            break;
        case 0x380:
            if ((u32)D_8013B9D8_textCursor.counter < (s16)pc[1]) {
                goto done;
            }
            pc++;
            break;
        case 0x3C0:
            w = D_800EC410_game.room;
            if (w == 0x13 || w == 0x24) {
                Cd_PlayXA_80011F6C(0x28);
            } else {
                m = 0;
                switch (Room_Kind_80010CA4(w)) {
                case 2:
                    m = 1;
                    break;
                case 4:
                    m = 2;
                    break;
                case 5:
                    m = 3;
                    break;
                case 7:
                    m = 4;
                    break;
                case 10:
                    m = 5;
                    break;
                case 11:
                    m = 6;
                    break;
                }
                Cd_PlayXA_80011F6C(m | 0x10);
            }
            break;
        }
        pc++;
    }
done:
    D_8013B9D8_textCursor.pc = pc;
    d = D_8013B9D8_textCursor.eyeSteps;
    if (d > 0) {
        s32 dx, dy, dz;
        dx = (D_8013B9D8_textCursor.eyeToX - D_8013B9D8_textCursor.eye.vx) / d;
        dy = (D_8013B9D8_textCursor.eyeToY - D_8013B9D8_textCursor.eye.vy) / d;
        dz = (D_8013B9D8_textCursor.eyeToZ - D_8013B9D8_textCursor.eye.vz) / d;
        D_8013B9D8_textCursor.eyeSteps = --d;
        D_8013B9D8_textCursor.eye.vx += dx;
        D_8013B9D8_textCursor.eye.vy += dy;
        D_8013B9D8_textCursor.eye.vz += dz;
    }
    d = D_8013B9D8_textCursor.targetSteps;
    if (d > 0) {
        s32 dx, dy, dz;
        dx = (D_8013B9D8_textCursor.targetToX - D_8013B9D8_textCursor.target.vx) / d;
        dy = (D_8013B9D8_textCursor.targetToY - D_8013B9D8_textCursor.target.vy) / d;
        dz = (D_8013B9D8_textCursor.targetToZ - D_8013B9D8_textCursor.target.vz) / d;
        D_8013B9D8_textCursor.targetSteps = --d;
        D_8013B9D8_textCursor.target.vx += dx;
        D_8013B9D8_textCursor.target.vy += dy;
        D_8013B9D8_textCursor.target.vz += dz;
    }
    for (e = D_8013AF24_textEvents; e->unk7 >= 0; e++) {
        if ((u8)e->unk7 == 0) {
            continue;
        }
        D_8013B9D8_textCursor.x = e->unk0;
        D_8013B9D8_textCursor.y = e->unk2;
        switch (e->unk6) {
        case 0:
            Briefing_DrawStageInfo_80139248();
            break;
        case 1:
            break;
        case 2:
            if (D_800EC410_game.frame % 30 < 15) {
                Briefing_DrawBanner_80139508();
                if (D_800F4410_gameHi.unk12E != 0x13 && D_800F4410_gameHi.unk12E != 0x24 && D_800EC410_game.frame % 30 == 0) {
                    Sound_PlaySE_800878D0(0xAF);
                }
            }
            break;
        }
    }
}
