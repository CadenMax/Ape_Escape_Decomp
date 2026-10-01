#include "ctx.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2[2];
    u16 unk4;
    u16 unk6;
    u16 unk8;
    u16 unkA;
    u8 unkC;
    u8 unkD;
    u8 unkE[2];
} Struct80069148;

typedef struct {
    s32 count;
    Struct80069148 *ptr;
} Struct800B99B0;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 w;
} Vec80069148;

extern Struct800B99B0 D_800B99B0_vramMoveList;
extern void func_80028A58(Vec80069148 *, u16, u16);

// Runs a list of VRAM rectangle copies (MoveImage); room-file section type 32
// via Room_Enter, NULL clears the list (D_800B99B0_vramMoveList).
void Vram_MoveList_80069148(Struct80069148 *p) {
    Vec80069148 rect;
    s32 type;
    s32 one;
    s32 two;

    if (p == 0) {
        D_800B99B0_vramMoveList.count = 0;
        D_800B99B0_vramMoveList.ptr = 0;
        return;
    }
    D_800B99B0_vramMoveList.ptr = p;
    while (p->unk0 != 0) {
        type = p->unk0;
        one = 1;
        two = 2;
        if (type == one) {
            goto caseA;
        }
        if (type == two) {
            goto caseB;
        }
        goto next;
    caseA:
        if (p->unk1 != type) {
            goto next;
        }
    caseB:
        rect.x = p->unk4;
        rect.y = p->unk6;
        rect.z = p->unkC;
        rect.w = p->unkD;
        func_80028A58(&rect, p->unk8, p->unkA);
    next:
        D_800B99B0_vramMoveList.count++;
        p++;
    }
}
