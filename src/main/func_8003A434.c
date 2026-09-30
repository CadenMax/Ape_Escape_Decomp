#include "ctx.h"
#include "monkey.h"

typedef struct {
    u32 unk0;
    u8 pad4[0xB - 4];
    u8 unkB;
    u8 padC[0x18 - 0xC];
} Entry18;

typedef struct {
    u8 pad0[2];
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8[8][8];
} Tbl;

typedef struct {
    u8 pad0[0x18];
    s32 unk18;
} Hdr;

typedef struct {
    u8 pad0[0x8174];
    u8 unk8174[8];
    u8 pad817C[0x81BC - 0x817C];
    s32 unk81BC;
    u8 pad81C0[0x8248 - 0x81C0];
    s32 unk8248;
} Gfx;

typedef struct {
    u32 unk0;
    u32 unk4;
} Unk8;

extern Monkey *D_800B4DC8_curMonkey;
extern Hdr *D_800B4DD4;
extern Gfx D_800EC410;
extern s16 D_800B4DD8;
extern s16 D_800AEC48;
extern Tbl *D_800B4DCC;
extern Entry18 *D_800B4DC0;
extern Unk8 D_800AEA20_monkeyActionInfo[];

extern u16 func_80032E50(void);
extern void func_80033028(void);
extern s32 func_80040DB0(s16);
extern void func_80034F18(u16, VECTOR *);
extern s32 func_8003388C(s16, s16);
extern void func_800331D0(void);
extern s32 func_80033A0C(void);
extern void func_80039B50(void);
extern u8 Monkey_SelectNode_8003B094(s16, s16);
extern void func_8003B694(s16, s16);
extern void func_80037928(void);
extern s32 func_80043420(s32, s32, s32);
extern void func_80034854(void);
extern void Monkey_SelectLOD_8003A35C(void);
extern void func_80033240(s32);

void func_8003A434(s16 arg0, u8 arg1, u8 arg2) {
    VECTOR vec;
    s32 i;
    s32 k;
    s32 id;
    u16 t;

    D_800B4DC8_curMonkey->id = arg0;
    D_800B4DC8_curMonkey->nearSlot = arg2;
    if (D_800B4DC8_curMonkey->state == 1) {
        D_800B4DC8_curMonkey->state = arg1;
        if (!((D_800B4DC8_curMonkey->flags.w >> 30) & 1) && arg1 == 4) {
            func_80033028();
        }
        return;
    }
    D_800B4DC8_curMonkey->state = arg1;
    if (arg1 == 2) {
        return;
    }
    D_800B4DC8_curMonkey->unk154 = -1;
    D_800B4DC8_curMonkey->loopSnd0 = -1;
    D_800B4DC8_curMonkey->flags.w &= ~0x200000;
    D_800B4DC8_curMonkey->unk158 = 0;
    D_800B4DC8_curMonkey->loopSnd1 = -1;
    D_800B4DC8_curMonkey->unk220 = 0xC8;
    D_800B4DC8_curMonkey->unk4E = 0;
    D_800B4DC8_curMonkey->unk79 = 0;
    D_800B4DC8_curMonkey->unk8C = 0x64;
    D_800B4DC8_curMonkey->unk8E = 0x3E8;
    D_800B4DC8_curMonkey->dir.vx = 0x1000;
    D_800B4DC8_curMonkey->toDest.vx = 0x1000;
    D_800B4DC8_curMonkey->shadowSize = 0x50;
    // dir.vy/vz, toDest.vy/vz, angVel: raw stores keep the original order
    *(s16 *)((u8 *)D_800B4DC8_curMonkey + 0x62) = 0;
    *(s16 *)((u8 *)D_800B4DC8_curMonkey + 0x64) = 0;
    *(s16 *)((u8 *)D_800B4DC8_curMonkey + 0x6A) = 0;
    *(s16 *)((u8 *)D_800B4DC8_curMonkey + 0x6C) = 0;
    *(s16 *)((u8 *)D_800B4DC8_curMonkey + 0x84) = 0;
    *(s16 *)((u8 *)D_800B4DC8_curMonkey + 0x86) = 0;
    *(s16 *)((u8 *)D_800B4DC8_curMonkey + 0x88) = 0;
    D_800B4DC8_curMonkey->velDamp = 0xC8;
    D_800B4DC8_curMonkey->routeStep = 0;
    D_800B4DC8_curMonkey->waitCount = 0;
    D_800B4DC8_curMonkey->animTable = (void *)(D_800EC410.unk8248 + D_800B4DD4->unk18);
    if (D_800B4DC8_curMonkey->startNodeCount == 0) {
        id = func_80032E50() % D_800B4DD8;
    } else {
        { s32 kk = func_80032E50() % D_800B4DC8_curMonkey->startNodeCount;
        id = D_800B4DCC->unk8[arg0 % D_800AEC48][kk]; }
    }
    if (id == -1) {
        id = func_80032E50() % D_800B4DD8;
    }
    for (i = 0; i < 6; i++) {
        D_800B4DC8_curMonkey->nodeHistory[i] = id;
    }
    func_80040DB0(D_800B4DC8_curMonkey->nodeHistory[0]);
    func_80034F18(id, &vec);
    if (!(D_800B4DC0[D_800B4DC8_curMonkey->nodeHistory[1]].unk0 & 0x400) || D_800EC410.unk8174[D_800B4DC8_curMonkey->id] != 5) {
        D_800B4DC8_curMonkey->posX = vec.vx;
        D_800B4DC8_curMonkey->posY = vec.vy;
        D_800B4DC8_curMonkey->posZ = vec.vz;
    }
    for (i = 0; i < 6; i++) {
        D_800B4DC8_curMonkey->nodeHistory[i] = id;
    }
    if (func_80033A0C() != 0) {
        { u16 r = func_80032E50();
        t = D_800B4DC8_curMonkey->nodeHistory[0];
        k = r % D_800B4DC0[t].unkB; }
        D_800B4DC8_curMonkey->nodeHistory[0] = func_8003388C(t, k);
    }
    if (!((D_800B4DC8_curMonkey->flags.w >> 30) & 1) && arg1 == 4) {
        func_80033028();
    }
    D_800B4DC8_curMonkey->contact = 0;
    D_800B4DC8_curMonkey->animData = D_800EC410.unk81BC;
    D_800B4DC8_curMonkey->catchFlash = 1;
    D_800B4DC8_curMonkey->dir.pad = 2;
    func_800331D0();
    D_800B4DC8_curMonkey->unk44 = 0x40;
    D_800B4DC8_curMonkey->unk30 = 0;
    D_800B4DC8_curMonkey->unk34 = 0;
    D_800B4DC8_curMonkey->unk38 = 0;
    if (((D_800AEA20_monkeyActionInfo[D_800B4DC8_curMonkey->action].unk4 >> 4) & 1) && func_80033A0C() == 0) {
        D_800B4DC8_curMonkey->unk46 = -0x100;
    } else {
        D_800B4DC8_curMonkey->unk46 = 0x100;
    }
    if (func_80033A0C() != 0 || (D_800B4DC8_curMonkey->edgeFlags & 0x2000000)) {
        D_800B4DC8_curMonkey->collFlags = -0x4000;
    } else {
        D_800B4DC8_curMonkey->collFlags = -0x8000;
    }
    D_800B4DC8_curMonkey->unk48 = 0;
    D_800B4DC8_curMonkey->unk92 = 0;
    D_800B4DC8_curMonkey->unkEA = 0;
    D_800B4DC8_curMonkey->unkEE = 0;
    D_800B4DC8_curMonkey->unkF0 = 0;
    D_800B4DC8_curMonkey->flags.w &= ~0x10000000;
    D_800B4DC8_curMonkey->flags.w &= ~0x20000000;
    D_800B4DC8_curMonkey->unkEC = -1;
    D_800B4DC8_curMonkey->flags.w &= ~0x40000000;
    D_800B4DC8_curMonkey->flags.w &= ~0x80000000;
    D_800B4DC8_curMonkey->flags.w &= ~0x30000;
    if (D_800B4DC0[D_800B4DC8_curMonkey->nodeHistory[0]].unk0 & 0x400) {
        if (D_800B4DC0[D_800B4DC8_curMonkey->nodeHistory[1]].unkB == 1) {
            D_800B4DC8_curMonkey->nodeHistory[0] = func_8003388C(D_800B4DC8_curMonkey->nodeHistory[0], 0);
            func_80034F18(D_800B4DC8_curMonkey->nodeHistory[0], &vec);
        } else {
            vec.vx += 100;
            vec.vy += 100;
            vec.vz += 100;
        }
        D_800B4DC8_curMonkey->dest = vec;
        func_80039B50();
    } else {
        func_80034F18(D_800B4DC8_curMonkey->nodeHistory[0], &vec);
        D_800B4DC8_curMonkey->dest = vec;
        D_800B4DC8_curMonkey->posX -= 2;
        D_800B4DC8_curMonkey->posZ -= 2;
        if (D_800B4DC0[D_800B4DC8_curMonkey->nodeHistory[0]].unk0 & 0x40) {
            D_800B4DC8_curMonkey->dest.vx = D_800B4DC8_curMonkey->posX + 500;
            D_800B4DC8_curMonkey->dest.vy = D_800B4DC8_curMonkey->posY;
            D_800B4DC8_curMonkey->dest.vz = D_800B4DC8_curMonkey->posZ + 500;
            func_80039B50();
        } else {
            func_80039B50();
            Monkey_SelectNode_8003B094(0, 1);
        }
    }
    func_80040DB0(D_800B4DC8_curMonkey->nodeHistory[1]);
    func_8003B694(D_800B4DC8_curMonkey->nodeHistory[1], D_800B4DC8_curMonkey->nodeHistory[0]);
    func_80037928();
    if (!(D_800B4DC8_curMonkey->edgeFlags & 2) && !(D_800B4DC0[D_800B4DC8_curMonkey->nodeHistory[0]].unk0 & 0x400)) {
        D_800B4DC8_curMonkey->posY = func_80043420(D_800B4DC8_curMonkey->posX, D_800B4DC8_curMonkey->posY - 0xC8, D_800B4DC8_curMonkey->posZ);
    }
    func_80034854();
    D_800B4DC8_curMonkey->lod = 0xFF;
    Monkey_SelectLOD_8003A35C();
    if (D_800B4DC0[D_800B4DC8_curMonkey->nodeHistory[0]].unk0 & 0x40) {
        func_80033240(0xB);
    }
    if (func_80033A0C() != 0) {
        func_80033240(0xB);
    }
}
