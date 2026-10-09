#ifndef TEXTCURSOR_H
#define TEXTCURSOR_H

// The control block of the scripted screens (docs/script-screens.md): one per module,
// D_80139B70_textCursor (results, bns.01D800), D_8013B9D8_textCursor (briefing,
// bns.021800) and D_80138CE0_textCursor (new gadget, bns.02D000). 0x60 bytes: the
// next symbol (the five animated models, e.g. D_80139BD0_models / D_80138D40_models)
// starts at +0x60. The first 0x10 bytes are the glyph cursor read by *_DrawText
// (x, y, clut, tpage, ot, scale); the rest is the script, camera and wipe state
// of *_RunScript, *_Update and *_Main. The results module also reaches `clut`
// through the absolute alias D_80139B74, which stays as it is.
typedef struct TextCursor {
    s16 x;                  // 0x00 text position; *_DrawText advances it; *_RunScript sets it from each text event
    s16 y;                  // 0x02
    u16 clut;               // 0x04 glyph CLUT (0x3FDF, or 0x1B in the race and briefing screens)
    u16 tpage;              // 0x06 glyph texture page (0x26; 6 in the era intro)
    u32 *ot;                // 0x08 OT slot for the text: &game.db[bufIdx].otTerm (Game + 0x4080), set every frame, so it draws after ot[0]
    s32 scale;              // 0x0C glyph size (0x10 or 0x20)
    SVECTOR eye;            // 0x10 camera eye (script op 0x40 n=17), first argument of *_LookAt
    SVECTOR target;         // 0x18 camera target (script op 0x40 n=16), second argument of *_LookAt
    u16 *pc;                // 0x20 script program counter; *pc == 0x3FC0 is the end
    u16 *loopPc;            // 0x24 loop mark (op 0x240 sets it, op 0x280 jumps back)
    s16 wipePhase;          // 0x28 open/close wipe: 0 = start, 1 = running, 2 = done
    s16 wipeStep;           // 0x2A wipe frame, 0..11 opening, 10..0 closing
    s16 wipeBuf;            // 0x2C draw buffer frozen on screen during the wipe; picks tpage 0x180/0x190
    u8 pad2E[2];
    void *counterLimits;            // 0x30 a section of the file at 0x80154000 (results: entry 12, Results_Update_801368FC; new gadget:
                            //      the section at +0x1C, func_801383B4). Only NewGadget_RunScript_801374CC reads it, as
                            //      {count; {u16, u16} ents[]}: once `counter` passes every entry's second halfword it sets
                            //      counterFlags bit 1. Probably a list of counter thresholds; what the entries mean is not known
    s16 eyeToX;             // 0x34 camera eye lerp destination (op 0x40 n=19) ...
    s16 eyeToY;             // 0x36
    s16 eyeToZ;             // 0x38
    s16 eyeSteps;           // 0x3A ... and the frames left
    s16 targetToX;          // 0x3C camera target lerp destination (op 0x40 n=18) ...
    s16 targetToY;          // 0x3E
    s16 targetToZ;          // 0x40
    s16 targetSteps;        // 0x42 ... and the frames left
    s32 wait;               // 0x44 script wait count (op 0x1C0 sets it, op 0x200 counts it down)
    s32 unk48;              // 0x48 results: bits hiding models 0/1; briefing: amusement-park intro; new gadget: gadget id
    s32 xaTrack;            // 0x4C XA voice line played by op 0x3C0 (results, new gadget)
    s32 resultLoopAnim;              // 0x50 results only (Results_SelectVoiceAndRank_80138F8C): 0, or for time attack 4 = slower than
                            //      the rank-time table's first entry, 5-7 = this run's rank 1-3 when it beats the best time's
                            //      rank, else 3 = new best time, 8 = not; script op 0x400 copies it into models[n].unk70, the
                            //      animation entry Results_UpdateModels_80137F48 loops back to. Probably the result reaction anim
    u8 pad54[4];
    u32 counterFlags;       // 0x58 bit 0 = `counter` running (op 0x300), bit 1 = it passed the last `unk30` entry
                            //      (new gadget; results and briefing set bit 1 on every counted frame)
    s32 counter;            // 0x5C frame counter for ops 0x340 / 0x380
} TextCursor;

#endif
