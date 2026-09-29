#include "ctx.h"

typedef struct Actor {
    u8 pad0[4];
    s16 unk4;
    u8 pad6[0x32];
    s32 unk38;
} Actor;

typedef struct Entity {
    u8 pad0[0x32];
    u8 unk32;
    u8 pad33[0x4E];
    u8 unk81;
    u8 pad82[0x2E];
} Entity;

typedef struct Unk800E6990 {
    u8 pad0[0x18];
    u8 unk18;
    u8 pad19[0x19];
    u8 unk32;
    u8 pad33[0xB];
    u8 unk3E;
    u8 pad3F[2];
    u8 unk41;
    u8 pad42[4];
    u8 unk46;
} Unk800E6990;

typedef struct Unk800E53E0 {
    u8 pad0[0x158];
    s32 unk158;
    u8 pad15C[4];
    s32 unk160;
} Unk800E53E0;

typedef struct Unk800EC2A0 {
    u8 pad0[0x5E];
    u16 unk5E;
    u8 pad60[0x92];
    s8 unkF2;
} Unk800EC2A0;

typedef struct Unk800EC410 {
    u8 pad0[0x812E];
    u16 unk812E;
    u8 pad8130[0x28];
    u16 unk8158;
} Unk800EC410;

extern u8 D_800E69C2;
extern u8 D_800E69D6;
extern Unk800E53E0 D_800E53E0;
extern Unk800E6990 D_800E6990_cameraCtl;
extern Unk800EC2A0 D_800EC2A0_player;
extern Unk800EC410 D_800EC410;
extern Entity *D_800B4E00_cameras;

extern void Sound_PlaySE_800878D0(s32);
extern void func_80048768(void);
extern void func_80048450(void);
extern void func_8004B530(void);
extern s32 func_8005DCA8(void);
extern void func_800489AC(void);
extern s32 func_8004D124(void);
extern void func_8004B4D8(void);
extern void func_800483B8(void);
extern void func_80047674(Entity *);
extern void func_8004ACA4(Actor *);

void func_80048474(Actor *arg0) {
    Entity *ent;
    s32 state;
    s32 anim;

    if (D_800E69C2 == 1) {
        if (D_800E53E0.unk158 & D_800E53E0.unk160 & 5) {
            func_80048450();
            arg0->unk38 = arg0->unk4;
            func_80048768();
            Sound_PlaySE_800878D0(5);
        }
    } else if (func_8004D124() == 0) {
        if (D_800E53E0.unk158 & D_800E53E0.unk160 & 1) {
            if (D_800EC410.unk812E == 0x13 || D_800EC410.unk812E == 0x24) {
                func_800489AC();
            } else {
                state = D_800EC410.unk8158;
                if (state != 1) {
                    if (state != 0 && state < 4) {
                        func_800489AC();
                    } else if (D_800EC2A0_player.unkF2 != 2) {
                        if (D_800EC2A0_player.unkF2 == 3) {
                            if (D_800E69D6 == 1) {
                                func_8004B530();
                            } else {
                                anim = D_800EC2A0_player.unk5E;
                                switch (anim) {
                                case 0:
                                case 3:
                                case 5:
                                case 8:
                                case 9:
                                case 10:
                                case 16:
                                case 17:
                                case 19:
                                case 128:
                                case 129:
                                case 130:
                                case 131:
                                case 132:
                                case 133:
                                case 134:
                                case 135:
                                    func_8004B4D8();
                                    break;
                                }
                            }
                        } else {
                            anim = D_800EC2A0_player.unk5E;
                            if (anim < 0 || (anim >= 2 && anim != 0x46)) {
                                func_800489AC();
                            } else {
                                func_800483B8();
                            }
                        }
                    }
                }
            }
        }
        if (D_800E53E0.unk158 & D_800E53E0.unk160 & 4) {
            if (D_800E6990_cameraCtl.unk46 == 1) {
                func_8004B530();
            } else if (D_800E6990_cameraCtl.unk32 != 1 && D_800E6990_cameraCtl.unk3E == 0 &&
                       D_800E6990_cameraCtl.unk41 == 0 && D_800EC410.unk8158 != 1 &&
                       func_8005DCA8() != 0) {
                ent = &D_800B4E00_cameras[D_800E6990_cameraCtl.unk18];
                if (ent->unk32 < 0xF) {
                    func_80047674(ent);
                    ent->unk81 = 0;
                    Sound_PlaySE_800878D0(4);
                }
            }
        }
    }
    func_8004ACA4(arg0);
}
