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
extern u8 D_8013B01C_levelPicture[];
#define D_80170000_slotPictureTims ((TimSlot *)0x80170000)
extern char D_8013ADE8_strTimPmode[];

extern s32 MemCard_SlotLastLevel_801399FC(s32);
extern void func_8002AE38(TRect *rect, u32 *data);
extern void func_800A3800(char *fmt, u32 arg);

s32 MemCard_LoadSlotPicture_8013A490(s32 slotNo) {
    TRect4 rects;
    TRect rect2;
    u32 *p;
    u32 type;
    s32 idx;
    s32 slot;

    rects = D_8013ADC8_slotPictureRects;
    idx = (s16)slotNo;
    slot = MemCard_SlotLastLevel_801399FC(idx);
    slot = D_8013B01C_levelPicture[slot];
    rect2.x = 0x1C0;
    rect2.y = slotNo + 0xFC;
    rect2.w = 0x100;
    rect2.h = 1;

    p = &D_80170000_slotPictureTims[slot].id;
    if (*p == 0x10) {
        p++;
        type = *p & 0xF;
        if (type == 2) {
            func_8002AE38(&rects.r[idx], p + 4);
        } else if (type >= 2) {
            if (type < 0xA) {
                if (type >= 8) {
                    p++;
                    func_8002AE38(&rect2, p + 3);
                    p += (*p >> 2);
                    func_8002AE38(&rects.r[idx], p + 3);
                } else {
                    func_800A3800(D_8013ADE8_strTimPmode, *(volatile u32 *)p);
                }
            } else {
                func_800A3800(D_8013ADE8_strTimPmode, *(volatile u32 *)p);
            }
        } else {
            func_800A3800(D_8013ADE8_strTimPmode, *(volatile u32 *)p);
        }
    }
    return 0;
}
