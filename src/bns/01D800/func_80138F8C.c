#include "ctx.h"

typedef struct {
    u8 pad0[0x8128];
    u16 unk8128;
    u16 pad812A;
    u16 unk812C;
    u16 unk812E;
    u8 pad8130[4];
    u16 unk8134;
    u8 pad8136[0x12];
    u32 unk8148;
    u32 unk814C;
} Foo;

typedef struct {
    u8 pad0[0x48];
    s32 unk48;
    s32 unk4C;
    s32 unk50;
} Bar;

extern Foo D_800EC410;
extern Bar D_80139B70_textCursor;
extern s32 D_80139BBC;

extern s32 Save_LevelStatus_80096660(s32);
extern s32 Save_ProgressByte_8009648C(s32);
extern s32 Room_Level_80010CC0(s32);
extern s16 *TimeAttack_RankTimes_80097F40(s32);

void func_80138F8C(void) {
    s16 *p;
    s32 a3;
    s32 a1;

    D_80139B70_textCursor.unk48 = 0;
    D_80139B70_textCursor.unk4C = 0;
    D_80139B70_textCursor.unk50 = 0;
    if (D_800EC410.unk8128 == 0xC || D_800EC410.unk8128 == 0x14) {
        if (Save_LevelStatus_80096660(0x11) > 0) {
            if (Save_ProgressByte_8009648C(4) != 5) {
                D_80139B70_textCursor.unk48 |= 1;
            }
        }
        if (Save_LevelStatus_80096660(0x11) > 0) {
            if (Save_ProgressByte_8009648C(5) != 5) {
                D_80139B70_textCursor.unk48 |= 2;
            }
        }
    }
    switch (D_800EC410.unk8128) {
    case 0xC:
        if (!(D_80139B70_textCursor.unk48 & 2)) {
            if (Save_LevelStatus_80096660(D_800EC410.unk812C) >= 2) {
                D_80139B70_textCursor.unk4C = 0x20;
            } else {
                D_80139B70_textCursor.unk4C = 0x1F;
            }
        }
        break;
    case 0x14:
        p = TimeAttack_RankTimes_80097F40(Room_Level_80010CC0(D_800EC410.unk812E));
        a3 = 0;
        a1 = 0;
        if (p[0] < D_800EC410.unk8148) {
            D_80139B70_textCursor.unk50 = 4;
            if (!(D_80139B70_textCursor.unk48 & 2)) {
                D_80139B70_textCursor.unk4C = 0x25;
            }
        } else {
            if (p[0] >= D_800EC410.unk814C) {
                a3 = 1;
                if (p[1] >= D_800EC410.unk814C) {
                    a3 = 2;
                    if (p[2] >= D_800EC410.unk814C) {
                        a3 = 3;
                    }
                }
            }
            if (p[0] >= D_800EC410.unk8148) {
                a1 = 1;
                if (p[1] >= D_800EC410.unk8148) {
                    a1 = 2;
                    if (p[2] >= D_800EC410.unk8148) {
                        a1 = 3;
                    }
                }
            }
            if (a3 >= a1) {
                if (D_800EC410.unk8148 < D_800EC410.unk814C) {
                    if (!(D_80139B70_textCursor.unk48 & 2)) {
                        D_80139B70_textCursor.unk4C = 0x24;
                    }
                    D_80139B70_textCursor.unk50 = 3;
                } else {
                    D_80139B70_textCursor.unk4C = 0;
                    D_80139B70_textCursor.unk50 = 8;
                }
            } else {
                switch (a1) {
                case 1:
                    D_80139B70_textCursor.unk4C = 0x21;
                    D_80139B70_textCursor.unk50 = 5;
                    break;
                case 2:
                    D_80139B70_textCursor.unk4C = 0x22;
                    D_80139B70_textCursor.unk50 = 6;
                    break;
                case 3:
                    D_80139B70_textCursor.unk4C = 0x23;
                    D_80139B70_textCursor.unk50 = 7;
                    break;
                }
                if (D_80139B70_textCursor.unk48 & 2) {
                    D_80139B70_textCursor.unk4C = 0;
                }
            }
        }
        break;
    case 0x19:
        if (D_800EC410.unk8134 == 8) {
            D_80139BBC = 0x2A;
        } else {
            D_80139BBC = 0x29;
        }
        break;
    }
}
