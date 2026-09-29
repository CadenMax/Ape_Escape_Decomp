#include "ctx.h"

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 w;
} Vec4h;

typedef struct {
    Vec4h v[4];
    s16 unk20;
    s16 unk22;
    s8 unk24;
    s8 unk25;
    s8 unk26;
    s8 unk27;
    u8 unk28;
    u8 unk29;
    u8 unk2A;
    u8 unk2B;
} StructB8D80;

typedef struct {
    u8 pad0[0x24];
    s16 unk24;
    s16 unk26;
    s16 unk28;
    s16 unk2A;
    s16 unk2C;
    s16 unk2E;
} StructEC2A0;

typedef struct {
    u8 pad0[0x8100];
    s32 unk8100;
    u8 pad8104[0x8260 - 0x8104];
    Vec4h unk8260;
    Vec4h unk8268;
} StructEC410;

typedef struct Actor {
    u8 pad0[4];
    s16 unk4;
    u8 pad6[0x32 - 0x6];
    u8 unk32;
    u8 unk33;
    u8 pad34[4];
    s32 unk38;
    u8 pad3C[4];
    s32 unk40;
} Actor;

extern StructB8D80 D_800B8D80;
extern StructEC2A0 D_800EC2A0_player;
extern StructEC410 D_800EC410;
extern Actor *D_800B4E00_cameras;
extern u8 D_800E69A8;

extern void func_800A3820(void *, s32, s32);
extern void EventCam_Start_8004D3BC(s32);
extern void func_800469B0(s32 arg0);
extern void func_80048D30(Actor *, u16 *, s32);
extern void func_8005DD48(void);

void func_8004D42C(void) {
    Vec4h sp10;
    Vec4h sp18;
    Vec4h sp20;

    func_800A3820(&sp20, 0, 8);
    sp20.x = D_800EC2A0_player.unk24;
    sp20.y = D_800EC2A0_player.unk28;
    sp20.z = D_800EC2A0_player.unk2C;
    sp18 = sp20;

    if (D_800B8D80.unk20 != 0) {
        D_800B8D80.unk20--;
        if (D_800B8D80.unk20 == 0) {
            if (D_800B8D80.unk29 == 0) {
                if (D_800B8D80.unk28 != 0) {
                    EventCam_Start_8004D3BC(D_800B8D80.unk28 - 1);
                    D_800B8D80.unk22 = 0;
                } else {
                    D_800EC410.unk8100 = 0;
                    func_80048D30((Actor *)((u8 *)D_800B4E00_cameras + D_800E69A8 * 176), (u16 *)&sp18, 0x333);
                    func_8005DD48();
                    return;
                }
            } else if (D_800B8D80.unk24 == 0) {
                D_800EC410.unk8100 = 0;
                func_80048D30((Actor *)((u8 *)D_800B4E00_cameras + D_800E69A8 * 176), (u16 *)&sp18, 0x333);
                return;
            }
        }

        if (D_800B8D80.unk28 == 0) {
            if (D_800B8D80.unk20 < 5 || D_800B8D80.unk22 != 0) {
                s32 val;
                if (D_800B8D80.unk22 != 0) {
                    val = D_800B8D80.unk22 * 31;
                    D_800B8D80.unk22--;
                } else {
                    val = (4 - D_800B8D80.unk20) * 31;
                }
                func_800469B0(val);
            }
        }

        sp10.x = D_800B8D80.v[0].x + D_800B8D80.v[2].x;
        sp10.y = D_800B8D80.v[0].y + D_800B8D80.v[2].y;
        sp10.z = D_800B8D80.v[0].z + D_800B8D80.v[2].z;
        D_800EC410.unk8260 = D_800B8D80.v[0];
        D_800EC410.unk8268 = sp10;

        {
            Vec4h *p0 = &D_800B8D80.v[0];
            Vec4h *p1 = &D_800B8D80.v[1];
            Vec4h *p2 = &D_800B8D80.v[2];
            Vec4h *p3 = &D_800B8D80.v[3];

            p0->x += p1->x;
            p0->y += p1->y;
            p0->z += p1->z;
            p2->x += p3->x;
            p2->y += p3->y;
            p2->z += p3->z;
        }
    }
}
