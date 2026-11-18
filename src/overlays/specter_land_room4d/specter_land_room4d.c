// specter_land_room4d.c: Specter Land room 0x4D's swinging pair mechanism, 0x8013D000-0x8013D39C,
// Mechanism_SwingPairInit_8013D000 .. Mechanism_SwingPairApply_8013D1C4 in address order (3 functions). One of the
// developers' original files, recovered from the link layout: it opens the overlay, at its load address; it runs to
// the end of the overlay's code, where the data begins (build/tu-map/bns.tsv). Every object starts 16-aligned here,
// so only 1 of its function starts could begin an object unseen (16-aligned, no padding before it); it shows
// nothing either way, so it is one file as far as the layout shows. The file name is ours: no string in the overlay
// names a source file. One setting builds the whole file: GCC 2.8.1 -O2 -G0 with gas.
#include "ctx.h"
#include "game.h"
#include "roomobj.h"
#include "roommodel.h"
#include "collision.h"
#include "sound.h"
#include "libgte.h"

s32 Mechanism_SwingPairApply_8013D1C4(Mechanism *self);

s32 Mechanism_SwingPairInit_8013D000(Mechanism *self) {
    self->state = SWINGPAIR_SHUT;
    self->unk10 = 0x4E3;
    self->unk6 = 0;
    self->unk14 = 0;
    return 0;
}

s32 Mechanism_SwingPairUpdate_8013D020(Mechanism *self) {
    RoomObj *obj;
    s32 t;
    s32 u;

    obj = &D_800EC410_game.roomObjs[self->roomObj];

    switch (self->state) {
    case SWINGPAIR_OPEN:
        if (self->unk10 > 0x200 && self->unk6 == 0) {
            Sound_PlaySEAt_80087AF8(0x77, (Vec3u *)obj);
        }

        self->unk6 += self->unk8;
        if (self->unk10 < self->unk6) {
            self->unk6 = self->unk10;

            if (self->unk10 >= 0x200) {
                self->unk14 = 0;
                self->state = SWINGPAIR_HELD_OPEN;
            } else {
                self->state = SWINGPAIR_CLOSE;
            }
        }

        Mechanism_SwingPairApply_8013D1C4(self);
        break;
    case SWINGPAIR_CLOSE:
        self->unk6 -= self->unkE;
        if (self->unk6 < 0) {
            self->unk6 = 0;
            t = self->unk10;
            if (t < 0x200) {
                self->state = SWINGPAIR_SHUT;
                u = 0x4E3;
            } else {
                self->state = SWINGPAIR_OPEN;
                u = t / 3;
            }

            self->unk10 = u;
        }

        Mechanism_SwingPairApply_8013D1C4(self);
        break;
    case SWINGPAIR_HELD_OPEN:
        if (self->unk12 < ++self->unk14) {
            self->state = SWINGPAIR_CLOSE;
        }

        Mechanism_SwingPairApply_8013D1C4(self);
        break;
    // the explicit cases 1, 3 and 4 make the jump table start at state 1
    case 1:
    case 3:
    case SWINGPAIR_SHUT:
        break;
    }

    return 0;
}

s32 Mechanism_SwingPairApply_8013D1C4(Mechanism *self) {
    SVECTOR rot;
    CollisionShape *e;
    s32 type;
    s32 x;

    type = D_800B4E24_roomModels[self->unkA].model->flags & ROOMMODEL_MATRIX_TYPE_MASK;
    if (type != ROOMMODEL_TYPE_OWN_MATRIX) {
        return 0;
    }

    rot.vz = 0;
    rot.vx = 0;
    rot.vy = self->unk6;
    RotMatrixZYX(&rot, (MATRIX *)D_800B4E24_roomModels[self->unkA].rotOrMtx);

    if ((D_800B4E24_roomModels[self->unkC].model->flags & ROOMMODEL_MATRIX_TYPE_MASK) != type) {
        return 0;
    }

    rot.vz = 0;
    rot.vx = 0;
    // "* -1" keeps the sign-extending lh; a plain negation narrows to lhu
    rot.vy = self->unk6 * -1;
    RotMatrixZYX(&rot, (MATRIX *)D_800B4E24_roomModels[self->unkC].rotOrMtx);

    if (self->state == SWINGPAIR_HELD_OPEN) {
        return 0;
    }

    rot.vy = 0;
    rot.vx = 0;
    rot.vz = -0x1000;
    e = Collision_AllocShape_80072280();
    if (e == 0) {
        return 0;
    }

    e->dir = rot;
    x = D_800B4E24_roomModels[self->unkA].posX;
    e->x = x + (D_800B4E24_roomModels[self->unkC].posX - x) / 2;
    e->y = D_800B4E24_roomModels[self->unkA].posY;
    e->z = D_800B4E24_roomModels[self->unkA].posZ;
    e->radius = 0x100;
    e->attack = 1;
    e->flags = COLLSHAPE_KNOCK_AIRBORNE | 3;
    Collision_Set_80071EA4(6, e, 0);
    return 0;
}
