// specter_land_room45.c: Specter Land room 0x45's mechanisms, 0x8013D000-0x8013D6A4,
// Mechanism_ProgressCutsceneInit_8013D000 .. Mechanism_PickRoom46FilesInit_8013D66C in address order (7 functions).
// One of the developers' original files, recovered from the link layout: it opens the module, at its load address;
// it runs to the end of the module's code, where the data begins (build/tu-map/bns.tsv). Every object starts
// 16-aligned here, so only 2 of its function starts could begin an object unseen (16-aligned, no padding before
// them); none of them shows anything either way, so it is one file as far as the layout shows. The file name is
// ours: no string in the module names a source file. One setting builds the whole file: GCC 2.8.1 -O2 -G0
// -mhard-float with gas, pinned for each of its functions (tools/compiler_assignments.json).
#include "ctx.h"
#include "game.h"
#include "roomobj.h"
#include "player.h"

#define ABS(x) ((x) >= 0 ? (x) : -(x))

typedef struct Zone {
    s32 type;                           // trigger zone type
    u8 pad4[0x24];
} Zone;

typedef struct Eff {
    VECTOR pos;
    u8 pad10[8];
    SVECTOR rot;
    s16 radius;                         // CollisionShape.radius
    u8 pad22[2];
    s16 unk24;
    s16 flags;                          // CollisionShape.flags
} Eff;

extern s32 D_800EC310_playerStateFlags;
extern u16 D_800AE9D0_rand1;

extern u32 Save_ProgressByte_8009648C(u32 idx);
extern s32 Mechanism_Trigger_8008FD10(s16 idx, Mechanism *other);
extern s32 Sound_SetBGMVolume_80086488(s32 mode, s32 vol);
extern s32 Cutscene_IsActive_8009B880(void);
extern void Cutscene_Request_8009B890(u8 scene);
extern s32 Sound_PlayLooped_800879B8(s32 quietStart, s32 sound);
extern s32 Sound_StopSE_80088144(s32 sound, s32 handle);
extern void Effect_DrawBolt_8006F2D4(SVECTOR *from, SVECTOR *to, u16 seed);
extern int Sound_SetSEPosVolume_80087C0C(int unused, short handle, short range, void *position);
extern Eff *Collision_AllocShape_80072280(void);
extern void Collision_Set_80071EA4(s32, Eff *, s32);
extern s32 Room_SetRoom46Files_80010CDC(s32);

s32 Mechanism_ProgressCutsceneInit_8013D000(Mechanism *self) {
    RoomObj *obj;
    Mechanism *ent;

    self->state = self->unk8;
    self->unk6 = 0;

    if (D_800EC410_game.gameMode == 0x13) {
        return 0;
    }

    if (self->state == 5) {
        obj = &D_800EC410_game.roomObjs[self->roomObj];
        obj->flags |= 0x8000;
        ent = &D_800EC410_game.mechanisms[self->unkE];
        ent->unkC = 1;
        ent = &D_800EC410_game.mechanisms[self->unk10];
        ent->unkC = 1;
    } else if ((u16)(self->state - 2) < 2) {
        obj = &D_800EC410_game.roomObjs[self->roomObj];
        obj->flags |= 0x8000;
    }

    return 0;
}

s32 Mechanism_ProgressCutsceneUpdate_8013D0FC(Mechanism *self) {
    s32 r;
    s32 r2;
    s32 f;
    RoomObj *obj;

    if (D_800EC410_game.gameMode == 0x13) {
        return 0;
    }

    switch (self->state) {
    case 0:
        r = Save_ProgressByte_8009648C(5);
        if (r != 5) {
            return 0;
        }

        if (Save_ProgressByte_8009648C(4) != r) {
            return 0;
        }

        if (D_800EC410_game.transitionReq.b != 3) {
            return 0;
        }

        f = D_800EC310_playerStateFlags & 0xF0;
        if (f != 0x10 && f != 0x20 && f != 0x30) {
            return 0;
        }

        self->state = 1;
        self->unk6 = 0;
        obj = &D_800EC410_game.roomObjs[self->roomObj];
        obj->flags |= 0x8000;
        Sound_SetBGMVolume_80086488(2, 0x28);
        Cutscene_Request_8009B890(6);
        return 0;
    case 1:
        if (Cutscene_IsActive_8009B880() != 0) {
            return 0;
        }

        Sound_SetBGMVolume_80086488(0, 0);
        self->state = 3;
        break;
    case 2:
    case 3:
    case 4:
        r2 = Save_ProgressByte_8009648C(8);
        if (r2 != 5) {
            return 0;
        }

        self->state = r2;
        Mechanism_Trigger_8008FD10(self->unkE, self);
        Mechanism_Trigger_8008FD10(self->unk10, self);
        break;
    case 5:
        break;
    }

    return 0;
}

s32 Mechanism_ZoneTypeByProgressInit_8013D2A0(Mechanism *self) {
    if (D_800EC410_game.gameMode == 0x13) {
        return 0;
    }

    if (Save_ProgressByte_8009648C(10) != 5) {
        ((Zone *)D_800EC410_game.triggerZones)[4].type = 4;
    }

    return 0;
}

s32 Mechanism_EmptyUpdate_8013D300(void) {
    return 0;
}

s32 Mechanism_ZapBarrierInit_8013D308(Mechanism *self) {
    Mechanism *ent;

    ent = &D_800EC410_game.mechanisms[self->unk8];
    self->unk6 = 0;

    if (ent->state >= 2) {
        self->state = 1;
    } else {
        self->state = 0;
        self->unk16 = Sound_PlayLooped_800879B8(1, 0x66);
    }

    return 0;
}

s32 Mechanism_ZapBarrierUpdate_8013D388(Mechanism *self) {
    SVECTOR p0;
    SVECTOR p1;
    SVECTOR rot;
    VECTOR pos;
    Eff *e;
    s32 i;
    s32 d;
    s32 c;
    s32 dz;
    SVECTOR *pp;
    u16 t;
    Mechanism *ent;
    Player *pl;
    s32 dx;
    s32 x;
    s32 z;

    if (self->state == 0) {
        ent = &D_800EC410_game.mechanisms[self->unk8];
        if (ent->state >= 2) {
            self->state = 1;
            Sound_StopSE_80088144(0x66, self->unk16);
        } else {
            for (i = 0; i < 5; i++) {
                p1.vx = 0xD80;
                d = -((i + 1) * 0x2C0) / 6;
                pp = &p1;
                p0.vx = 0xD80;
                p0.vz = -0x300;
                p1.vz = -0x700;
                p0.vy = p1.vy = d;
                c = (u8)D_800EC410_game.frame;
                t = D_800AE9D0_rand1 * 5 + 1;
                D_800AE9D0_rand1 = t;
                Effect_DrawBolt_8006F2D4(&p0, pp, c * (t >> 8));
                D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
                Effect_DrawBolt_8006F2D4(&p0, pp, (u8)D_800EC410_game.frame * (D_800AE9D0_rand1 >> 8));
            }

            rot.vx = 0xD00;
            rot.vy = -0x12E;
            rot.vz = -0x500;
            Sound_SetSEPosVolume_80087C0C(0x66, self->unk16, 0x1800, &rot);
            pl = &D_800EC2A0_player;
            x = pl->posX;
            dx = x - 0xD80;
            if (dx < 0) {
                dx = -dx;
            }

            if (dx < 0x101) {
                z = pl->posZ;
                dz = ABS(z + 0x500);
                if (dz < 0x201) {
                    rot.vz = 0;
                    rot.vy = 0;
                    rot.vx = 0;
                    pos.vx = x;
                    pos.vz = z;
                    pos.vy = pl->posY;

                    if (dz < 0x1C1) {
                        pos.vx = x + 0x40;
                        rot.vx = -0x1000;
                    } else if (z >= -0x4FF) {
                        pos.vz = z - 0x40;
                        rot.vz = 0x1000;
                    } else {
                        pos.vz = z + 0x40;
                        rot.vz = -0x1000;
                    }

                    e = Collision_AllocShape_80072280();
                    if (e != 0) {
                        e->rot = rot;
                        e->pos.vx = pos.vx;
                        e->pos.vy = pos.vy;
                        e->pos.vz = pos.vz;
                        e->radius = 0x80;
                        e->unk24 = 0x401;
                        e->flags = 0x202;
                        Collision_Set_80071EA4(6, e, 0);
                    }
                }
            }
        }
    }

    return 0;
}

s32 Mechanism_PickRoom46FilesInit_8013D66C(void) {
    if (Save_ProgressByte_8009648C(8) == 5) {
        Room_SetRoom46Files_80010CDC(1);
    } else {
        Room_SetRoom46Files_80010CDC(0);
    }

    return 0;
}
