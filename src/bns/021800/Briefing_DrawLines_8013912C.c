#include "ctx.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
} TriEntry;

typedef struct {
    s16 x;
    s16 y;
} Pos2D;

extern Pos2D D_8013B9D8_textCursor;
extern u8 D_8013B4CC_messages[];

extern void *Briefing_NthString_801361D8(void *, s16);
extern void Briefing_DrawText_80139660(void *);

/* Draws up to `n` lines, each {message index, x, y}; a negative index ends the
 * list. Messages come from D_8013B4CC_messages: 0 "Capture", 1/2 "monkeys",
 * 3 "remaining", 4 "This stage has been", 5 "CLEARED", 6 "more monkeys",
 * 7 "COMPLETED", 8 "Beat the best time.", 9 "-RULE-", 10 "First to goal wins,",
 * 11 "Go catch Specter.", 12 "Monkey", 13 "Specter Coin". */
void Briefing_DrawLines_8013912C(TriEntry *arg0, s32 arg1) {
    if ((arg1 > 0) && (arg0[0].unk0 >= 0)) {
        D_8013B9D8_textCursor.x = arg0[0].unk2;
        D_8013B9D8_textCursor.y = arg0[0].unk4;
        Briefing_DrawText_80139660(Briefing_NthString_801361D8(&D_8013B4CC_messages, arg0[0].unk0));
        if ((arg1 >= 2) && (arg0[1].unk0 >= 0)) {
            D_8013B9D8_textCursor.x = arg0[1].unk2;
            D_8013B9D8_textCursor.y = arg0[1].unk4;
            Briefing_DrawText_80139660(Briefing_NthString_801361D8(&D_8013B4CC_messages, arg0[1].unk0));
            if ((arg1 >= 3) && (arg0[2].unk0 >= 0)) {
                D_8013B9D8_textCursor.x = arg0[2].unk2;
                D_8013B9D8_textCursor.y = arg0[2].unk4;
                Briefing_DrawText_80139660(Briefing_NthString_801361D8(&D_8013B4CC_messages, arg0[2].unk0));
            }
        }
    }
}
