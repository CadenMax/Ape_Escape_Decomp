#include "ctx.h"

typedef struct {
    u8 type;                            // entry type (1, 2, 3; 0 ends the list)
    u8 unk1;
    u8 unk2[2];
    u16 x;                              // VRAM x: copy source (Vram_MoveList types 1/2, Vram_AnimateTextures types 1/3); copy destination of Vram_AnimateTextures type 2
    u16 y;                              // VRAM y: copy source (Vram_MoveList types 1/2, Vram_AnimateTextures types 1/3); copy destination of Vram_AnimateTextures type 2
    u16 x2;                             // second VRAM x: copy destination (Vram_MoveList types 1/2, Vram_AnimateTextures types 1/3); scroll source of Vram_AnimateTextures type 2
    u16 y2;                             // second VRAM y: copy destination (Vram_MoveList types 1/2, Vram_AnimateTextures types 1/3); scroll source of Vram_AnimateTextures type 2
    u8 w;                               // rect width
    u8 h;                               // rect height (also the type-2 scroll period)
    u8 unkE[2];
} Struct80069148;

typedef struct {
    s32 count;
    Struct80069148 *ptr;
} Struct800B99B0;

typedef struct {
    s16 x;
    s16 y;
    s16 w;                              // RECT.w
    s16 h;                              // RECT.h
} Vec80069148;

extern Struct800B99B0 D_800B99B0_vramMoveList;
extern void MoveImage(Vec80069148 *, u16, u16);

// Runs a list of VRAM rectangle copies (MoveImage: type 2 always, type 1 only when unk1 is 1) and keeps the list
// and its entry count in D_800B99B0_vramMoveList for Vram_AnimateTextures; room-file section type 32 via Room_Enter
// (also the level select module). NULL clears the list.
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

    while (p->type != 0) {
        type = p->type;
        // one/two in locals: hoists the type constants into saved registers; needed for the byte match
        one = 1;
        two = 2;
        if (type == one || type == two) {
            if (type != one || p->unk1 == type) {
                rect.x = p->x;
                rect.y = p->y;
                rect.w = p->w;
                rect.h = p->h;
                MoveImage(&rect, p->x2, p->y2);
            }
        }

        D_800B99B0_vramMoveList.count++;
        p++;
    }
}
