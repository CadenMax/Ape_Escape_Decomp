#include "ctx.h"

typedef struct {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} TRect;

typedef struct {
    TRect r[4];
} TRect4;

typedef struct {
    u32 id;
    u32 flag;
    u8 pad[0xA18];
} TimSlot;

extern TRect4 D_8013ADC8_slotPictureRects;
extern u8 D_8013B01C_stagePicture[];
#define D_80170000_slotPictureTims ((TimSlot *)0x80170000)
extern char D_8013ADE8_strTimPmode[];

extern s32 CardMenu_SlotLastStage_801399FC(s32);
extern void LoadImage2(TRect *rect, u32 *data);
extern void printf(char *fmt, u32 arg);

// SetState also passes the slot's room as a second argument; it is not read.
s32 CardMenu_LoadSlotPicture_8013A490(s32 slotNo) {
    TRect4 rects;
    TRect rect2;
    u32 *p;
    u32 type;
    s32 idx;
    s32 pic;

    rects = D_8013ADC8_slotPictureRects;
    idx = (s16)slotNo;
    pic = CardMenu_SlotLastStage_801399FC(idx);
    pic = D_8013B01C_stagePicture[pic];
    rect2.x = 0x1C0;
    rect2.y = slotNo + 0xFC;
    rect2.w = 0x100;
    rect2.h = 1;

    p = &D_80170000_slotPictureTims[pic].id;
    if (*p == 0x10) {
        p++;
        type = *p & 0xF;
        switch (type) {
        case 2:
            LoadImage2(&rects.r[idx], p + 4);
            break;
        case 8:
        case 9:
            p++;
            LoadImage2(&rect2, p + 3);
            p += (*p >> 2);
            LoadImage2(&rects.r[idx], p + 3);
            break;
        default:
            printf(D_8013ADE8_strTimPmode, *p);
            break;
        }
    }

    return 0;
}
