#include "ctx.h"
#include "pad.h"
#include "player.h"
#include "gadget.h"

typedef struct Obj {
    u8 pad0[0x2C];
    u32 contact;                        // CollisionShape.contact
} Obj;

typedef struct Eff {
    s32 x;                              // CollisionShape.x (position)
    s32 y;                              // CollisionShape.y
    s32 z;                              // CollisionShape.z
    s32 moveX;                          // CollisionShape.moveX (velocity)
    s32 moveY;                          // CollisionShape.moveY
    s32 moveZ;                          // CollisionShape.moveZ
    SVECTOR unk18;                      // set to the player's dir here; include/collision.h keeps it as pad18
    s16 radius;                         // CollisionShape.radius (radius)
    s16 height;                         // CollisionShape.height (height)
    s16 unk24;
    s16 flags;                          // CollisionShape.flags (collision flags)
} Eff;

typedef struct Scratch {
    u8 pad0[0x28];
    MATRIX m;
    s32 unk48;
} Scratch;

extern SVECTOR D_800A5FD0;
extern Gadgets D_800F51E0_gadgets;
extern s16 D_800F51E6_punchReach;
extern Player D_800EC2A0_player;
extern Pad D_800E53E0_pad;
extern u16 D_800E555A_padRightState;
extern u16 D_800E5562_padRightMag;
extern u16 D_800EC2FE_playerState;
extern s32 D_800EC310_playerStateFlags;
extern s32 D_800F4EF4;
extern MATRIX D_800F4810_poseMat1;

extern void Player_SetState_80064268(s32);
extern void Pad_Vibrate_8001418C(s32, s32, s32);
extern void Sound_PlaySE_800878D0(s32);
extern void Gadget_SetShown_8007CD6C(s32);
extern void Matrix_Identity_8004639C(MATRIX *);
extern void CompMatrix(MATRIX *, MATRIX *, MATRIX *);
extern void MagicPunch_Draw_8007CB40(MATRIX *, s32, s32);
extern Eff *Collision_AllocShape_80072280(void);
extern void Collision_Set_80071EA4(s32, void *, void *);

void MagicPunch_Update_8007A574(void) {
    u8 unused[0x50];
    SVECTOR sv;
    Scratch *sc = (Scratch *)0x1F800000;
    Gadgets *p;
    Gadgets *pa;
    Gadgets *pb;
    Gadgets *pc;
    Eff *o;
    MATRIX *m;
    MATRIX *mm;
    s32 st;
    s32 t;
    s32 snd;
    s32 y;

    // sv is never read, but the original performs this copy; needed for the byte match
    sv = D_800A5FD0;
    sc->unk48 = D_800F4EF4;
    pa = &D_800F51E0_gadgets;
    st = pa->u.magicPunch.state;
    if (st == 2) {
        pa->u.magicPunch.reachTarget = 0x400;
        if (D_800E555A_padRightState == 0) {
            pa->u.magicPunch.state = 0;
        }
        if (D_800EC2FE_playerState == 0x82) {
            Player_SetState_80064268(1);
        }
    } else {
        switch (D_800EC2A0_player.state) {
        case 0x80:
            switch (D_800EC2A0_player.animFrame) {
            case 0:
                if (D_800E53E0_pad.rightMag < 0x79) {
                    pa->u.magicPunch.state = 0;
                    pa->u.magicPunch.reachTarget = 0x400;
                } else {
                    pa->u.magicPunch.state = 1;
                    // volatile: forces the reload of rightMag after the compare; needed for the byte match
                    pa->u.magicPunch.reachTarget = *(volatile u16 *)&D_800E53E0_pad.rightMag << 5;
                }
                break;
            case 0xD:
                if (st != 0) {
                    pa->u.magicPunch.state = 0;
                    pa->u.magicPunch.reachTarget = (D_800E53E0_pad.rightMag << 3) + 0x400;
                    if (D_800E53E0_pad.state.s.right != 0) {
                        D_800EC2A0_player.animFrame--;
                    }
                }
                break;
            }
            break;
        case 0x82:
            pa->u.magicPunch.state = 0;
            pa->u.magicPunch.reachTarget = (D_800E5562_padRightMag << 3) + 0x400;
            break;
        case 0x81:
            t = D_800EC2A0_player.animFrame - 0x13;
            if (t == 0) {
                pa->u.magicPunch.state = 1;
                pa->u.magicPunch.reachTarget = 0x1000;
            } else if (t >= 0xE) {
                pa->u.magicPunch.state = 0;
                pa->u.magicPunch.reachTarget = 0x400;
            }
            break;
        default:
            D_800F51E0_gadgets.u.magicPunch.reachTarget = 0x400;
            D_800F51E0_gadgets.u.magicPunch.state = 0;
            D_800F51E0_gadgets.u.magicPunch.fistShape = 0;
            break;
        }
    }
    pb = &D_800F51E0_gadgets;
    snd = 0;
    if (pb->u.magicPunch.fistShape != 0) {
        if ((((Obj *)pb->u.magicPunch.fistShape)->contact >> 28) == 0xA) {
            snd = 0x1C;
            pb->u.magicPunch.reachTarget = 0x400;
            pb->u.magicPunch.state = 2;
            Pad_Vibrate_8001418C(1, 0xC8, 4);
        }
        pb->u.magicPunch.fistShape = 0;
    }
    pc = &D_800F51E0_gadgets;
    if (pc->u.magicPunch.armShape != 0) {
        if ((((Obj *)pc->u.magicPunch.fistShape)->contact >> 28) == 0xA) {
            snd = 0x1C;
            pc->u.magicPunch.reachTarget = 0x400;
            pc->u.magicPunch.state = 2;
            Pad_Vibrate_8001418C(1, 0xC8, 4);
        }
        pc->u.magicPunch.armShape = 0;
    }
    if (snd != 0) {
        Sound_PlaySE_800878D0(snd);
    }
    D_800F51E0_gadgets.u.magicPunch.reach = (D_800F51E0_gadgets.u.magicPunch.reach + D_800F51E0_gadgets.u.magicPunch.reachTarget) / 2;
    switch (D_800EC2FE_playerState) {
    case 0xE:
    case 0xF:
    case 0x31:
    case 0x32:
    case 0x33:
    case 0x38:
    case 0x39:
    case 0x3A:
    case 0x3B:
    case 0x3C:
    case 0x3D:
    case 0x3E:
    case 0x3F:
    case 0x40:
    case 0x41:
        Gadget_SetShown_8007CD6C(0);
        return;
    }
    Gadget_SetShown_8007CD6C(1);
    mm = &sc->m;
    if ((D_800EC310_playerStateFlags & 0xF0) == 0x80) {
        Matrix_Identity_8004639C(mm);
        sc->m.t[2] = -0x30;
        sc->m.t[1] = 0x20;
        CompMatrix(&D_800F4810_poseMat1, mm, mm);
        MagicPunch_Draw_8007CB40(mm, D_800F51E6_punchReach, 1);
    } else {
        MagicPunch_Draw_8007CB40(&D_800F4810_poseMat1, D_800F51E6_punchReach, 1);
    }
    p = &D_800F51E0_gadgets;
    if (p->u.magicPunch.state == 1 || (D_800EC2FE_playerState == 0x82 && D_800E53E0_pad.rightMag >= 0x79 && D_800E53E0_pad.rightFwd < 0xE10)) {
        o = Collision_AllocShape_80072280();
        if (o != 0) {
            o->unk18 = D_800EC2A0_player.dir;
            o->x = p->u.magicPunch.fist.vx;
            y = p->u.magicPunch.fist.vy;
            if (D_800EC2A0_player.state == 0x81) {
                y -= 0x40;
            }
            o->y = y;
            t = p->u.magicPunch.fist.vz;
            o->z = t;
            o->radius = 0x96;
            o->unk24 = 0x836;
            o->flags = 0x202;
            p->u.magicPunch.fistShape = (Obj *)o;
            Collision_Set_80071EA4(0xD, o, &D_800EC2A0_player);
        }
        o = Collision_AllocShape_80072280();
        if (o != 0) {
            o->unk18 = D_800EC2A0_player.dir;
            o->x = (D_800EC2A0_player.posX + D_800F51E0_gadgets.u.magicPunch.fist.vx) >> 1;
            y = D_800F51E0_gadgets.u.magicPunch.fist.vy;
            if (D_800EC2A0_player.state == 0x81) {
                y -= 0x40;
            }
            o->y = y;
            o->z = (D_800EC2A0_player.posZ + D_800F51E0_gadgets.u.magicPunch.fist.vz) >> 1;
            o->radius = 0x96;
            o->unk24 = 0x836;
            o->flags = 0x202;
            D_800F51E0_gadgets.u.magicPunch.armShape = (Obj *)o;
            Collision_Set_80071EA4(0xC, o, &D_800EC2A0_player);
        }
    }
}
