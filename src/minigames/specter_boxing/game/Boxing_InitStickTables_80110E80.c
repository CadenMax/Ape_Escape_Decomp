// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES_D_80169238_deadzoneRing
#include "ctx.h"
#include "mini2_inline.h"

// Declared as `Vec2s D_80169238_deadzoneRing[]` (boxing.h declares `s16 D_80169238_deadzoneRing[][2]`): the shipped
// code in this file needs it.
Vec2s D_80169238_deadzoneRing[0x400];

// Data only this file uses. A definition here is placed at its original address; what is still extern
// lives in the image's disassembly.
s16 D_80135E0A_stickRange = 0;

// Data other files use too (declared in their headers), defined in the file that owns it.
s16 D_8012E354_sinTable[] = {
    0, 6, 13, 19, 25, 31, 38, 44, 50, 57, 63, 69, 75, 82, 88, 94, 100, 107, 113, 119, 125, 132, 138, 144, 150, 156,
    163, 169, 175, 181, 187, 194, 200, 206, 212, 218, 224, 230, 237, 243, 249, 255, 261, 267, 273, 279, 285, 291,
    297, 303, 309, 315, 321, 327, 333, 339, 345, 351, 357, 363, 369, 374, 380, 386, 392, 398, 403, 409, 415, 421,
    426, 432, 438, 443, 449, 455, 460, 466, 472, 477, 483, 488, 494, 499, 505, 510, 516, 521, 526, 532, 537, 543,
    548, 553, 558, 564, 569, 574, 579, 584, 590, 595, 600, 605, 610, 615, 620, 625, 630, 635, 640, 645, 650, 654,
    659, 664, 669, 674, 678, 683, 688, 692,
};
s16 D_80135E08_deadzoneInner = 0;
s32 D_80169030_deadzoneScale[0x81];

void Boxing_InitStickTables_80110E80(s16 a, s16 b) {
    s16 i;
    s32 q;
    s16 w;

    if (a >= 0x40) {
        a = 0x40;
    }

    if (b < 2) {
        b = 1;
    }

    if (b >= 0x400) {
        b = 0x400;
    }

    D_80135E08_deadzoneInner = a;
    D_80135E0A_stickRange = b;

    for (i = 0; i < 0x81; i++) {
        q = (D_8012E354_sinTable[i] << 7) / D_8012E354_sinTable[(i - 0x100) & 0x3FF];
        w = dist2d(q, 0x80);
        D_80169030_deadzoneScale[i] = (b * (w << 4)) / (w - a);
    }

    for (i = 0; i < 0x400; i++) {
        D_80169238_deadzoneRing[i].x = (D_8012E354_sinTable[i] * a) / 1024;
        D_80169238_deadzoneRing[i].y = (D_8012E354_sinTable[(i + 0x100) & 0x3FF] * a) / 1024;
    }
}
