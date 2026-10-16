#include "ctx.h"

typedef struct {
    char pad[8];
    s16 mode;                           // push direction mode for Mechanism_HazardBox (0-3 fixed, 4 away from the centre, 5/6 by side)
    char box[0x80];                     // the hazard box (x, y, z, sizeX, sizeY, sizeZ) kept in the entry from +0xA
} Struct80091DD8;

extern void Mechanism_HazardBox_80091E04(s16, char *, s32);

s32 HazardBox_Update_80091DD8(Struct80091DD8 *e) {
    Mechanism_HazardBox_80091E04(e->mode, e->box, 0x80);
    return 0;
}
