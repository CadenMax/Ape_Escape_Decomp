#include "ctx.h"

typedef struct ImgRect {
    s16 x;                              // RECT.x (LoadImage)
    s16 y;                              // RECT.y (LoadImage)
    s16 w;                              // RECT.w (LoadImage)
    s16 h;                              // RECT.h (LoadImage)
} ImgRect;

extern void LoadImage(ImgRect *arg0, void *arg1);

void Credits_LoadPicture_80136494(s32 index, s32 slot) {
    ImgRect rect;
    u32 *p;

    p = (u32 *)0x80155000;

    if (index != 0) {
        do {
            p += 2;
            p += p[0] >> 2;
            index--;
            p += p[0] >> 2;
        } while (index != 0);
    }

    p += 2;
    rect = *(ImgRect *)((u8 *)p + 4);
    rect.x = 0x1C0;
    rect.y = slot + 0xFE;
    LoadImage(&rect, (u8 *)p + 0xC);
    p += p[0] >> 2;
    rect = *(ImgRect *)((u8 *)p + 4);
    rect.x = (slot << 7) + 0x1C0;
    rect.y = 0;
    LoadImage(&rect, (u8 *)p + 0xC);
}
