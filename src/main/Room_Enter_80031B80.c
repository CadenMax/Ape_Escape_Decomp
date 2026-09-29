#include "ctx.h"

typedef struct {
    u8 b[4];
} Word4;

typedef struct {
    u8 b[8];
} Word8;

typedef union {
    u32 w;
    u8 b;
} Ent;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    u8 pad14[0xC];
    Word4 unk20;
    u8 unk24;
    u8 unk25;
    u8 unk26;
    u8 unk27;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
    u16 unk2E;
    u8 pad30[4];
    Ent unk34[8];
} LvlHdr;

typedef struct {
    s32 unk0;
    u8 pad4[0x8100 - 4];
    s32 unk8100;
    u8 pad8104[0x812A - 0x8104];
    u16 unk812A;
    u16 unk812C;
    u16 unk812E;
    u8 pad8130[2];
    u16 unk8132;
    u8 unk8134;
    u8 pad8135;
    u16 unk8136;
    u8 pad8138[0x8140 - 0x8138];
    u8 unk8140;
    u8 pad8141[0x8158 - 0x8141];
    u16 unk8158;
    u16 unk815A;
    u8 pad815C[0x819C - 0x815C];
    void *unk819C;
    void *unk81A0;
    u8 pad81A4[0x8210 - 0x81A4];
    void *unk8210;
    void *unk8214;
    void *unk8218;
    void *unk821C;
    void *unk8220;
    void *unk8224;
    void *unk8228;
    void *unk822C;
    void *unk8230;
    u8 pad8234[4];
    u32 *unk8238;
    void *unk823C;
    void *unk8240;
    u8 pad8244[4];
    void *unk8248;
    void *unk824C;
    void *unk8250;
    void *unk8254;
    void *unk8258;
    void *unk825C;
    u8 pad8260[0x8270 - 0x8260];
    u16 unk8270;
    u8 pad8272[0x8288 - 0x8272];
    s32 unk8288;
    u16 unk828C;
    u8 pad828E[2];
    s32 unk8290;
    s32 unk8294;
    u8 pad8298[0x82A8 - 0x8298];
    s32 unk82A8;
    s32 unk82AC;
    s32 unk82B0;
    s32 unk82B4;
    u8 pad82B8[0x82C0 - 0x82B8];
    u16 unk82C0;
    u16 unk82C2;
    u8 pad82C4[4];
    Word4 unk82C8;
} Gfx;

typedef struct {
    u8 pad0[0x18];
    s32 unk18;
    Word4 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
} Grid;

extern s32 D_800A8B34;
extern s32 D_800A8B38_demoPlaying;
extern s16 D_800AE9D0;
extern u16 D_800AE9D2;
extern Gfx D_800EC410;
extern s32 D_800E39A4;
extern s32 D_800F4E90[];
extern MATRIX D_800E9D20[];
extern MATRIX D_800F47F0[];
extern MATRIX D_800E7980_viewMatrix;
extern MATRIX D_800EC3F0;
extern u32 D_800F51E0_gadgets;
extern s32 D_80154240;
extern s32 D_80154000;
extern Word4 D_800AE9F4[];
extern Grid D_800EC060;
extern Word8 D_800A48D0;

extern void func_8008C0FC(void);
extern void func_8008C138(s32);
extern s32 Room_Kind_80010CA4(s32);
extern s32 Room_Level_80010CC0(s32);
extern void Matrix_Identity_8004639C(MATRIX *);
extern void func_8007B018(void);
extern void Vram_MoveList_80069148(void *);
extern void Ground_SetData_800433A0(void *);
extern void func_80071600(void);
extern void func_8009B8A8(void *);
extern void func_8009B4AC(void *, s32);
extern void func_8007169C(void *);
extern void func_800716F4(void *);
extern void func_8009B8C4(void *);
extern void func_8009B8D0(void *);
extern s32 func_80086FD8(s32, s32);
extern void func_80087460(void);
extern void func_80087534(void);
extern void func_80032418(void);
extern void func_80015D78(s32, s32, s32, s32);
extern void func_80086618(void);
extern void Room_SetupModels_8003246C(void);
extern s32 func_80043918(void);
extern void func_8007D150(void);
extern void func_8005CB3C(void);
extern void func_8005CC78(void);
extern void func_8005CCFC(void);
extern void func_8008DFC0(void);
extern void func_80071D9C(void);
extern void func_80032BDC(void);
extern void func_8007CDC0(void);
extern void func_800505E8(void);
extern void Monkeys_InitRoom_800395AC(void);
extern void func_8007BD14(void);
extern void func_80084B30(void);
extern void func_80059300(void);
extern void func_80069560(void);
extern void func_80088750(void);
extern void func_8005B558(void);
extern void func_8005ABB0(void);
extern void Items_SpawnRoom_80083540(void);
extern void func_8007B1CC(void);
extern void func_8005E81C(Word8 *, s32, u32);
extern void func_8009954C(void);

// Sets up room `level` (a room id) at entrance `arg1`: records its kind
// (D_800EC410+0x812A) and level number (+0x812C), walks the room file's sections,
// restarts music when needed and runs the room initialisers (Monkeys_InitRoom,
// pickups via func_80084B30 / Items_SpawnRoom, ...). Game_Transition calls it for
// reason 1 (enter a room) and 2.
s32 Room_Enter_80031B80(s32 level, s32 arg1) {
    Word8 buf;
    s32 *tbl;
    s32 *tbl2;
    LvlHdr *p;
    u8 *q;
    s32 i;
    s32 t;
    u16 old;
    void *a;
    u8 *base;
    s32 *src;
    u32 *dst;
    s32 *e;
    s32 d;
    s32 x, y;
    s32 z;
    s32 o0, o1, o2, o3, o4;

    D_800A8B34 = 0;
    if (level < 0x68) {
        if (level >= 0x63) {
            D_800A8B38_demoPlaying = 1;
            D_800EC410.unk0 = 0;
            D_800AE9D0 = 0x3039;
            D_800AE9D2 = 0xD432;
            D_800EC410.unk8140 = 0;
        } else {
            D_800A8B38_demoPlaying = 0;
        }
    } else {
        D_800A8B38_demoPlaying = 0;
    }
    if (D_800EC410.unk8136 == 2) {
        D_800AE9D0 = 0x3039;
        D_800EC410.unk0 = 0;
        D_800AE9D2 = 0xD432;
    }
    if (D_800EC410.unk8134 == 1) {
        D_800EC410.unk8100 = 1;
    } else {
        D_800EC410.unk8100 = 0;
    }
    func_8008C0FC();
    tbl = (s32 *)0x801544C4;
    tbl2 = (s32 *)0x80154504;
    func_8008C138(D_800E39A4);
    old = D_800EC410.unk812E;
    p = (LvlHdr *)(D_800EC410.unk819C = (void *)(tbl[3] + 0x80154000));
    D_800EC410.unk812A = Room_Kind_80010CA4(level);
    D_800EC410.unk812C = Room_Level_80010CC0(level);
    D_800EC410.unk812E = level;
    D_800EC410.unk8132 = arg1;
    D_800EC410.unk8158 = 0;
    D_800EC410.unk815A = 0;
    D_800EC410.unk82C0 = 0;
    D_800EC410.unk82C2 = 0;
    D_800EC410.unk8270 = 0;
    D_800F4E90[0] = 0x32;
    for (i = 0; i < 32; i++) {
        Matrix_Identity_8004639C(&D_800E9D20[i]);
        Matrix_Identity_8004639C(&D_800F47F0[i]);
    }
    Matrix_Identity_8004639C(&D_800E7980_viewMatrix);
    Matrix_Identity_8004639C(&D_800EC3F0);
    func_8007B018();
    Vram_MoveList_80069148(0);
    Ground_SetData_800433A0(0);
    func_80071600();
    func_8009B8A8(0);
    for (i = 0; i < 8; i++) {
        t = p->unk34[i].b;
        if (t == 0) {
            continue;
        }
        a = (s32 *)p + (p->unk34[i].w >> 8);
        switch (t) {
        case 64:
            func_8009B4AC(a, 1);
            D_800F51E0_gadgets |= 1;
            break;
        case 65:
            func_8009B4AC(a, 2);
            D_800F51E0_gadgets |= 2;
            break;
        case 32:
            Vram_MoveList_80069148(a);
            break;
        case 16:
            func_8007169C(a);
            break;
        case 17:
            func_800716F4(a);
            break;
        case 8:
            Ground_SetData_800433A0(a);
            break;
        case 48:
            func_8009B8A8(a);
            break;
        case 49:
            func_8009B8C4(a);
            break;
        case 50:
            func_8009B8D0(a);
            break;
        }
    }
    base = (u8 *)0x80154000;
    D_800EC410.unk825C = (void *)0x80102800;
    D_800EC410.unk824C = base + tbl[7];
    D_800EC410.unk8250 = base + tbl[6];
    D_800EC410.unk8258 = base + tbl[5];
    D_800EC410.unk8254 = base + tbl[9];
    D_800EC410.unk8248 = base + tbl[8];
    if (func_80086FD8(level, (s16)old) != 0) {
        dst = D_800EC410.unk8238;
        src = (s32 *)(base + tbl[0]);
        for (i = 0; i < (u32)(*tbl2 + 3) >> 2; i++) {
            *dst++ = *src++;
        }
        if (D_800EC410.unk8134 == 2) {
            if (level == 0x4B || level == 4 || level == 3 || level == 0x21 || level == 0x22 || level == 0x1E ||
                level == 0x20 || level == 6 || level == 8 || level == 9 || level == 0xA) {
                func_80087460();
                func_80087534();
            } else if (level == 0x48) {
                func_80087460();
            }
        }
    }
    D_800EC410.unk823C = (void *)0x80154000;
    D_800EC410.unk8294 = *(s32 *)0x80154240;
    if (*(s32 *)0x80154240 == 0) {
        D_800EC410.unk8240 = 0;
    } else {
        D_800EC410.unk8240 = (void *)0x80154244;
    }
    D_800EC410.unk81A0 = (s32 *)p + p->unk4;
    o1 = ((s32 *)p)[p->unk10 + 1];
    o0 = ((s32 *)p)[p->unk10];
    o2 = ((s32 *)p)[p->unk10 + 2];
    o3 = ((s32 *)p)[p->unk10 + 3];
    o4 = ((s32 *)p)[p->unk10 + 4];
    D_800EC410.unk8210 = (u8 *)&((s32 *)p)[p->unk10] + o1 + 2;
    D_800EC410.unk8218 = (u8 *)((s32 *)p + p->unk10) + o0 + 4;
    x = *(s16 *)((u8 *)&((s32 *)p)[p->unk10] + o0);
    D_800EC410.unk82A8 = x;
    y = *(s16 *)((u8 *)&((s32 *)p)[p->unk10] + o0 + 2);
    D_800EC410.unk82B0 = x << 8;
    D_800EC410.unk82AC = y;
    D_800EC410.unk82B4 = y << 8;
    D_800EC410.unk8214 = (u8 *)((s32 *)p + p->unk10) + o2 + 2;
    D_800EC410.unk828C = *(u16 *)((u8 *)&((s32 *)p)[p->unk10] + o2);
    D_800EC410.unk821C = (u8 *)((s32 *)p + p->unk10) + o3 + 2;
    D_800EC410.unk8220 = (u8 *)((s32 *)p + p->unk10) + o4 + 2;
    D_800EC410.unk822C = (s32 *)p + p->unk8;
    D_800EC410.unk8230 = (s32 *)p + p->unkC + 1;
    D_800EC410.unk8288 = ((s32 *)p)[p->unkC];
    D_800EC410.unk8224 = (u8 *)0x80154004 + tbl[4];
    z = *(s32 *)(tbl[4] + 0x80154000);
    D_800EC410.unk8290 = z;
    D_800EC410.unk8228 = (u8 *)tbl[4] + (z * 8 + 0x80154004);
    D_800EC410.unk82C8 = D_800AE9F4[level % 9];
    D_800EC060.unk1C = p->unk20;
    if (p->unk28 != 0) {
        i = p->unk2E - p->unk2C;
        if (i <= 0) {
            i = 1;
        }
        D_800EC060.unk24 = 0x1000000 / i;
        D_800EC060.unk28 = p->unk2C;
    } else {
        D_800EC060.unk28 = 0x4B0;
        D_800EC060.unk24 = 0;
    }
    D_800EC060.unk24 = 0xF000;
    D_800EC060.unk2C = D_800EC060.unk28 * 4 + 0x400;
    func_80032418();
    func_80015D78(0, 0, 0, 0);
    func_80086618();
    Room_SetupModels_8003246C();
    D_800EC060.unk18 = func_80043918();
    func_8007D150();
    func_8005CB3C();
    func_8005CC78();
    func_8005CCFC();
    func_8008DFC0();
    func_80071D9C();
    func_80032BDC();
    func_8007CDC0();
    func_800505E8();
    Monkeys_InitRoom_800395AC();
    func_8007BD14();
    func_80084B30();
    func_80059300();
    func_80069560();
    func_80088750();
    func_8005B558();
    func_8005ABB0();
    Items_SpawnRoom_80083540();
    func_8007B1CC();
    if (p->unk2A != 0) {
        buf = D_800A48D0;
        d = p->unk24 | (p->unk25 << 8);
        d |= p->unk26 << 16;
        d |= p->unk27 << 24;
        func_8005E81C(&buf, 0, d);
    }
    func_8009954C();
    return 0;
}
