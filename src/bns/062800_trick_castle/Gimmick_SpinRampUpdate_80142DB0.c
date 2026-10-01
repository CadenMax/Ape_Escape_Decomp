#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Anim {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
} Anim;

extern Game D_800EC410_game;
s32 Gimmick_SpinRampUpdate_80142DB0(Anim *self) {
    RoomObj *obj;
    SpawnEntry *trigger;
    s32 angle;
    s32 spin;

    obj = &D_800EC410_game.roomObjs[self->unk4];
    switch (self->unk2) {
    case 0:
        trigger = &D_800EC410_game.spawnEntries[self->unk8];
        if (trigger->state == 2) {
            self->unk2 = 1;
            self->unk6 = 0;
            if (self->unkA == 2) {
                obj->unk1C = 2;
                obj->unk36 = 0;
                obj->kind |= 0x103;
                obj->flags = (obj->flags & 0xFFF0) | 2;
                angle = obj->phase * 2;
                obj->phase = angle / 360;
            }
        }
        break;
    case 1:
        self->unk6++;
        if (self->unkE < self->unk6) {
            self->unk2 = 2;
            self->unk6 = self->unkE;
        }
        if (self->unkA == 1) {
            obj->unk2E = 360 - (self->unk6 * (360 - __builtin_abs(self->unkC))) / self->unkE;
            if (self->unkC < 0) {
                spin = obj->unk2E;
                obj->unk2E = -spin;
            }
        } else if (self->unkA == 2) {
            obj->unk2C = 360 - (self->unk6 * (360 - __builtin_abs(self->unkC))) / self->unkE;
            if (self->unkC < 0) {
                spin = obj->unk2C;
                obj->unk2C = -spin;
            }
        }
        break;
    case 2:
        break;
    }
    return 0;
}
