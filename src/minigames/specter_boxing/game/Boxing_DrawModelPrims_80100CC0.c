#include "ctx.h"
#include "libgpu.h"
#include "boxing.h"

extern s16 D_80135D98_bufIdx;
extern s32 NormalClip(s32, s32, s32);
extern s32 AverageZ3(u16, u16, u16);
extern void AddPrim(u32 *, void *);

// One record per primitive: packet type T twice (one per draw buffer, D_80135D98_bufIdx picks), then its 3 or 4
// vertex indices (byte offsets into sxy, halved for zt). The screen xy words are stored into the packet's x0.. slots.
#define TRI(T)                                                                      \
    for (; cnt != 0; cnt--) {                                                       \
        i0 = ((s32 *)(p + 2 * sizeof(T)))[0];                                       \
        i1 = ((s32 *)(p + 2 * sizeof(T)))[1];                                       \
        i2 = ((s32 *)(p + 2 * sizeof(T)))[2];                                       \
        xy0 = *(s32 *)(sxy + i0);                                                   \
        xy1 = *(s32 *)(sxy + i1);                                                   \
        xy2 = *(s32 *)(sxy + i2);                                                   \
        if (NormalClip(xy0, xy1, xy2) >= 0) {                                       \
            *(s32 *)(D_80135D98_bufIdx * sizeof(T) + p + offsetof(T, x0)) = xy0;    \
            *(s32 *)(D_80135D98_bufIdx * sizeof(T) + p + offsetof(T, x1)) = xy1;    \
            *(s32 *)(D_80135D98_bufIdx * sizeof(T) + p + offsetof(T, x2)) = xy2;    \
            AddPrim(ot - AverageZ3(*(u16 *)(zt + (i0 >> 1)), *(u16 *)(zt + (i1 >> 1)), *(u16 *)(zt + (i2 >> 1))), p + D_80135D98_bufIdx * sizeof(T)); \
        }                                                                           \
        p += 2 * sizeof(T) + 3 * sizeof(s32);                                       \
    }                                                                               \
    break;

#define QUAD(T)                                                                     \
    for (; cnt != 0; cnt--) {                                                       \
        i0 = ((s32 *)(p + 2 * sizeof(T)))[0];                                       \
        i1 = ((s32 *)(p + 2 * sizeof(T)))[1];                                       \
        i2 = ((s32 *)(p + 2 * sizeof(T)))[2];                                       \
        i3 = ((s32 *)(p + 2 * sizeof(T)))[3];                                       \
        xy0 = *(s32 *)(sxy + i0);                                                   \
        xy1 = *(s32 *)(sxy + i1);                                                   \
        xy2 = *(s32 *)(sxy + i2);                                                   \
        xy3 = *(s32 *)(sxy + i3);                                                   \
        if (NormalClip(xy0, xy1, xy2) >= 0 || NormalClip(xy1, xy3, xy2) >= 0) {     \
            *(s32 *)(D_80135D98_bufIdx * sizeof(T) + p + offsetof(T, x0)) = xy0;    \
            *(s32 *)(D_80135D98_bufIdx * sizeof(T) + p + offsetof(T, x1)) = xy1;    \
            *(s32 *)(D_80135D98_bufIdx * sizeof(T) + p + offsetof(T, x2)) = xy2;    \
            *(s32 *)(D_80135D98_bufIdx * sizeof(T) + p + offsetof(T, x3)) = xy3;    \
            AddPrim(ot - ((*(u16 *)(zt + (i0 >> 1)) + *(u16 *)(zt + (i1 >> 1)) + *(u16 *)(zt + (i2 >> 1)) + *(u16 *)(zt + (i3 >> 1))) >> 4), D_80135D98_bufIdx * sizeof(T) + p); \
        }                                                                           \
        p += 2 * sizeof(T) + 4 * sizeof(s32);                                       \
    }                                                                               \
    break;

// The model file header as read here: a count of primitive groups at 0x10, then their offsets from the file start.
typedef struct {
    u8 unk0[0x10];
    s32 unk10;                          // primitive group count
    s32 unk14[1];                       // offset of each group
} ModelFileHdr;

void Boxing_DrawModelPrims_80100CC0(u8 *base, u8 *sxy, u8 *zt, u32 *ot) {
    s32 *q;
    s32 n;
    s16 cnt;
    s16 type;
    s32 i0, i1, i2, i3;
    u8 *p;
    s32 xy0, xy1, xy2, xy3;

    n = ((ModelFileHdr *)base)->unk10;
    q = ((ModelFileHdr *)base)->unk14;

    for (; n != 0; n--) {
        p = base + *q++;
        cnt = ((u16 *)p)[0];
        type = ((u16 *)p)[1];
        p += 4;

        switch (type) {
        case 8:
            TRI(POLY_FT3)
        case 9:
            QUAD(POLY_FT4)
        case 10:
            TRI(POLY_GT3)
        case 11:
            QUAD(POLY_GT4)
        case 12:
            TRI(POLY_F3)
        case 13:
            QUAD(POLY_F4)
        case 14:
            TRI(POLY_G3)
        case 15:
            QUAD(POLY_G4)
        }
    }
}
