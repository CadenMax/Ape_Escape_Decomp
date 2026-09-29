#include "ctx.h"

typedef struct {
    u16 x;
    u16 y;
    u16 z;
    u16 w;
} UnkVec4;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} UnkVec4s;

typedef struct {
    u8 unk0[4];       /* 0x00 */
    s16 unk4;         /* 0x04 */
    u8 unk6[4];       /* 0x06 */
    UnkVec4 unkA;     /* 0x0A */
    u8 unk12[0x1E];   /* 0x12 */
    s8 unk30;         /* 0x30 */
    s8 unk31;         /* 0x31 */
    s8 unk32;         /* 0x32 */
    s8 unk33;         /* 0x33 */
    s32 unk34;        /* 0x34 */
    s32 unk38;        /* 0x38 */
    s32 unk3C;        /* 0x3C */
    s32 unk40;        /* 0x40 */
    u8 unk44[0x6C];   /* 0x44 */
} UnkB4E00;

typedef struct {
    u8 unk0[0x24];    /* 0x00 */
    u16 unk24;        /* 0x24 */
    u8 unk26[6];      /* 0x26 */
    u16 unk2C;        /* 0x2C */
} UnkEC2A0;

typedef struct {
    u8 unk0[0x8260];   /* 0x0000 */
    UnkVec4 unk8260;   /* 0x8260 */
} UnkEC410;

extern u8 D_800E69A8;
extern UnkB4E00 *D_800B4E00_cameras;
extern UnkEC2A0 D_800EC2A0_player;
extern UnkEC410 D_800EC410;

extern s32 func_80030200(UnkVec4s *arg0, UnkVec4s *arg1);
extern s32 Math_AngleXZ_80046360(s32 arg0, s32 arg1);

void func_80049534(void) {
    UnkVec4s sp10;
    UnkB4E00 *p;

    p = &D_800B4E00_cameras[D_800E69A8];
    p->unk33 = 1;
    p->unk32 = 0;
    p->unkA = D_800EC410.unk8260;
    p->unk30 = 0;
    p->unk38 = 0x460;
    p->unk4 = 0x460;
    sp10.x = D_800EC2A0_player.unk24 - p->unkA.x;
    sp10.y = 0;
    sp10.z = D_800EC2A0_player.unk2C - p->unkA.z;
    func_80030200(&sp10, &sp10);
    p->unk40 = Math_AngleXZ_80046360(-sp10.x, -sp10.z);
}
