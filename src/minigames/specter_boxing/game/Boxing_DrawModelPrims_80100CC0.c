#include "ctx.h"

extern s16 D_800BCE94_bufIdx;
extern s32 func_8011CF68(s32, s32, s32);
extern s32 func_8011CE28(u16, u16, u16);
extern void func_8011C3C8(u32 *, void *);

#define TRI(STRIDE, PSZ, O1, O2)                                                    \
    for (; cnt != 0; cnt--) {                                                       \
        i0 = ((s32 *)(p + (STRIDE) - 12))[0];                                       \
        i1 = ((s32 *)(p + (STRIDE) - 12))[1];                                       \
        i2 = ((s32 *)(p + (STRIDE) - 12))[2];                                       \
        v0 = *(s32 *)(sxy + i0);                                                    \
        v1 = *(s32 *)(sxy + i1);                                                    \
        v2 = *(s32 *)(sxy + i2);                                                    \
        if (func_8011CF68(v0, v1, v2) >= 0) {                                       \
            *(s32 *)(D_800BCE94_bufIdx * (PSZ) + p + 8) = v0;                              \
            *(s32 *)(D_800BCE94_bufIdx * (PSZ) + p + (O1)) = v1;                           \
            *(s32 *)(D_800BCE94_bufIdx * (PSZ) + p + (O2)) = v2;                           \
            func_8011C3C8(ot - func_8011CE28(*(u16 *)(zt + (i0 >> 1)), *(u16 *)(zt + (i1 >> 1)), *(u16 *)(zt + (i2 >> 1))), p + D_800BCE94_bufIdx * (PSZ)); \
        }                                                                           \
        p += (STRIDE);                                                              \
    }                                                                               \
    break;

#define QUAD(STRIDE, PSZ, O1, O2, O3)                                               \
    for (; cnt != 0; cnt--) {                                                       \
        i0 = ((s32 *)(p + (STRIDE) - 16))[0];                                       \
        i1 = ((s32 *)(p + (STRIDE) - 16))[1];                                       \
        i2 = ((s32 *)(p + (STRIDE) - 16))[2];                                       \
        i3 = ((s32 *)(p + (STRIDE) - 16))[3];                                       \
        v0 = *(s32 *)(sxy + i0);                                                    \
        v1 = *(s32 *)(sxy + i1);                                                    \
        v2 = *(s32 *)(sxy + i2);                                                    \
        v3 = *(s32 *)(sxy + i3);                                                    \
        if (func_8011CF68(v0, v1, v2) >= 0 || func_8011CF68(v1, v3, v2) >= 0) {     \
            *(s32 *)(D_800BCE94_bufIdx * (PSZ) + p + 8) = v0;                                                \
            *(s32 *)(D_800BCE94_bufIdx * (PSZ) + p + (O1)) = v1;                                             \
            *(s32 *)(D_800BCE94_bufIdx * (PSZ) + p + (O2)) = v2;                                             \
            *(s32 *)(D_800BCE94_bufIdx * (PSZ) + p + (O3)) = v3;                                             \
            func_8011C3C8(ot - ((*(u16 *)(zt + (i0 >> 1)) + *(u16 *)(zt + (i1 >> 1)) + *(u16 *)(zt + (i2 >> 1)) + *(u16 *)(zt + (i3 >> 1))) >> 4), D_800BCE94_bufIdx * (PSZ) + p); \
        }                                                                           \
        p += (STRIDE);                                                              \
    }                                                                               \
    break;

void Boxing_DrawModelPrims_80100CC0(u8 *base, u8 *sxy, u8 *zt, u32 *ot) {
    s32 *q;
    s32 n;
    s16 cnt;
    s16 type;
    s32 i0, i1, i2, i3;
    u8 *p;
    s32 v0, v1, v2, v3;

    n = *(s32 *)(base + 0x10);
    q = (s32 *)(base + 0x14);
    for (; n != 0; n--) {
        p = base + *q++;
        cnt = ((u16 *)p)[0];
        type = ((u16 *)p)[1];
        p += 4;
        switch (type) {
        case 8:
            TRI(0x4C, 0x20, 0x10, 0x18)
        case 9:
            QUAD(0x60, 0x28, 0x10, 0x18, 0x20)
        case 10:
            TRI(0x5C, 0x28, 0x14, 0x20)
        case 11:
            QUAD(0x78, 0x34, 0x14, 0x20, 0x2C)
        case 12:
            TRI(0x34, 0x14, 0xC, 0x10)
        case 13:
            QUAD(0x40, 0x18, 0xC, 0x10, 0x14)
        case 14:
            TRI(0x44, 0x1C, 0x10, 0x18)
        case 15:
            QUAD(0x58, 0x24, 0x10, 0x18, 0x20)
        }
    }
}
