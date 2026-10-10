#include "ctx.h"
#include "textcursor.h"

typedef struct {
    s16 message;                        // index into D_8013B4CC_messages; negative ends the list
    s16 x;                              // line x
    s16 y;                              // line y
} TriEntry;

extern TextCursor D_8013B9D8_textCursor;
extern u8 D_8013B4CC_messages[];

extern void *Briefing_NthString_801361D8(void *, s16);
extern void Briefing_DrawText_80139660(void *);

// Draws up to `n` lines (at most 3), each {message index, x, y}; a negative index ends the
// list. Messages come from D_8013B4CC_messages: 0 "Capture", 1/2 "monkeys",
// 3 "remaining", 4 "This stage has been", 5 "CLEARED", 6 "more monkeys",
// 7 "COMPLETED", 8 "Beat the best time.", 9 "-RULE-", 10 "First to goal wins." (ending in glyph 0xAC,
// which is '.': the EXE's "Now Loading" ends in AC AC AC; 0x7E is '!'), 11 "Go catch Specter.", 12 "Monkey", 13 "Specter Coin".
void Briefing_DrawLines_8013912C(TriEntry *lines, s32 n) {
    if ((n > 0) && (lines[0].message >= 0)) {
        D_8013B9D8_textCursor.x = lines[0].x;
        D_8013B9D8_textCursor.y = lines[0].y;
        Briefing_DrawText_80139660(Briefing_NthString_801361D8(&D_8013B4CC_messages, lines[0].message));
        if ((n >= 2) && (lines[1].message >= 0)) {
            D_8013B9D8_textCursor.x = lines[1].x;
            D_8013B9D8_textCursor.y = lines[1].y;
            Briefing_DrawText_80139660(Briefing_NthString_801361D8(&D_8013B4CC_messages, lines[1].message));
            if ((n >= 3) && (lines[2].message >= 0)) {
                D_8013B9D8_textCursor.x = lines[2].x;
                D_8013B9D8_textCursor.y = lines[2].y;
                Briefing_DrawText_80139660(Briefing_NthString_801361D8(&D_8013B4CC_messages, lines[2].message));
            }
        }
    }
}
