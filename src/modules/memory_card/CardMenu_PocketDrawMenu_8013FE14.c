#include "ctx.h"

extern char D_80141854_pocketMenuItems[];
extern void CardMenu_DrawText_80136000(char *text, int x, int y, unsigned char selected);

int CardMenu_PocketDrawMenu_8013FE14(int selected, short *enabled)
{
    int i;
    short active = 1;
    char (*text)[36] = (char (*)[36])D_80141854_pocketMenuItems;
    short *coords = (short *)D_80141854_pocketMenuItems - 2;

    for (i = 0; i < 7; i++) {
        if (enabled[i] == active) {
            if (selected == i) {
                CardMenu_DrawText_80136000(text[i], coords[i * 18], coords[i * 18 + 1], 1);
            } else {
                CardMenu_DrawText_80136000(text[i], coords[i * 18], coords[i * 18 + 1], 0);
            }
        }
    }

    return 0;
}
