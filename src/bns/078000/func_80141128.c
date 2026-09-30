#include "ctx.h"
#include "game.h"

typedef struct Unk70 {
    s16 unk0;
    s16 unk2;
} Unk70;

typedef struct Entity {
    u8 pad0[0x14];
    s32 unk14;
    u8 pad18[0x4];
    s16 unk1C;
    s16 unk1E;
    s16 unk20;
    s16 unk22;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 pad30[0x30];
    s16 unk60[4];
    s16 unk68[4];
    Unk70 *unk70;
    u16 unk74;
    u8 pad76[0x18];
    s8 unk8E;
} Entity;

extern Entity *D_800B4E84;
extern Game D_800EC410;
extern s16 D_800F4BF0[];
extern void *D_800EC418;
extern u8 D_800E7DC0[];
extern u16 D_800AE9D0;

extern void func_801407B4(void);
extern s16 func_80043420(s32, s32, s32);
extern void func_80014AA4(s16 *, s16 *, s32, s32);
extern void func_80015524(Entity *, s32);
extern void Model_ProjectVerts_80016A80(Entity *);
extern void Model_Draw_80017CF4(void *, u8 *, Entity *);
extern void Sound_PlaySE_800878D0(s32);
extern void func_8006B450(s16, s16, s16);
extern void Effect_Spawn_80069918(s32, s16 *);
extern void func_8006D5A8(s16 *);

void func_80141128(s32 arg0) {
    s16 sp[3];
    Entity *e;
    s32 tgt;
    s32 cur;
    u32 hw;
    u32 tmp;

    e = D_800B4E84;
    if (arg0 == 1) {
        func_801407B4();
        return;
    }
    D_800EC410.unk8298 = e->unk74;
    tgt = func_80043420(e->unk24, e->unk28, e->unk2C);
    cur = e->unk28;
    if (cur < tgt) {
        if ((tgt - cur) > 0x20) {
            e->unk28 = cur + 0x20;
        } else {
            e->unk28 = tgt;
        }
        e->unk70->unk2 = e->unk28;
    } else {
        hw = *(u16 *)0x1F8003F8;
        tmp = hw >> 1;
        hw &= 1;
        if (hw != 0) {
            tmp &= 7;
            if (tmp == 0) {
                e->unk8E = 0;
            }
        }
        e->unk28 = tgt;
        e->unk70->unk2 = e->unk28;
    }
    e->unk1C = e->unk24;
    e->unk1E = e->unk28 - 0x80;
    e->unk20 = e->unk2C;
    func_80014AA4(e->unk60, e->unk68, e->unk14, 0);
    D_800F4BF0[0] = 0;
    D_800F4BF0[1] = 0;
    D_800F4BF0[2] = 0;
    func_80015524(e, 1);
    Model_ProjectVerts_80016A80(e);
    Model_Draw_80017CF4(D_800EC418, D_800E7DC0, e);
    if (e->unk8E <= 0) {
        Sound_PlaySE_800878D0(0x79);
        func_8006B450(e->unk1C, e->unk1E, e->unk20);
        func_801407B4();
        return;
    }
    if (e->unk8E < 5) {
        sp[0] = e->unk1C + (((u16)(D_800AE9D0 = D_800AE9D0 * 5 + 1) >> 8) - 0x80);
        sp[1] = e->unk1E - ((u16)(D_800AE9D0 = D_800AE9D0 * 5 + 1) >> 9);
        sp[2] = e->unk20 + (((u16)(D_800AE9D0 = D_800AE9D0 * 5 + 1) >> 8) - 0x80);
        Effect_Spawn_80069918(7, sp);
        if (e->unk8E < 3) {
            func_8006D5A8(sp);
        }
    }
}
