#include "ctx.h"

extern char D_80141854[];
extern void func_80136000(char *text, int x, int y, unsigned char selected);

int func_8013FE14(int selected, short *enabled)
{
    int i;
    short active = 1;
    char (*text)[36] = (char (*)[36])D_80141854;
    short *coords = (short *)D_80141854 - 2;
    for (i = 0; i < 7; i++) {
        if (enabled[i] == active) {
            if (selected == i) {
                func_80136000(text[i], coords[i * 18], coords[i * 18 + 1], 1);
            } else {
                func_80136000(text[i], coords[i * 18], coords[i * 18 + 1], 0);
            }
        }
    }
    return 0;
}
