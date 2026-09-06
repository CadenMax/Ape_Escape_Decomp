#include "ctx.h"

typedef struct {
    unsigned int addr : 24;
    unsigned char len;
} P_TAG;

typedef struct {
    unsigned int addr : 24;
    unsigned char len;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 r1, g1, b1, p1;
    s16 x1, y1;
    u8 r2, g2, b2, p2;
    s16 x2, y2;
    u8 r3, g3, b3, p3;
    s16 x3, y3;
} MESH_POLY_G4;

typedef struct {
    u32 xy;
    u32 rgb;
} MESH_POINT;

typedef struct {
    s32 unk0;
    MESH_POLY_G4 *poly;
    u32 *ot;
} MESH_ENV;

#define mesh_setaddr(p, a) (((P_TAG *)(p))->addr = (u32)(a))
#define mesh_getaddr(p) ((u32)((P_TAG *)(p))->addr)
#define mesh_addPrim(ot, p) (mesh_setaddr(p, mesh_getaddr(ot)), mesh_setaddr(ot, p))

extern MESH_ENV D_800EC410;
extern MESH_POLY_G4 *D_800EC414;
extern MESH_POINT *D_80138568;

extern void func_8013748C(void);

void func_801376EC(void) {
    MESH_POLY_G4 *poly;
    MESH_POINT *src;
    MESH_POINT *next;
    u32 *ot;
    s32 i;
    s32 j;

    poly = D_800EC410.poly;
    src = D_80138568;
    ot = D_800EC410.ot + 0xFFF;
    func_8013748C();

    i = 0;
    do {
        j = 0;
        do {
            next = (j == 15) ? src - 15 : src + 1;

            *(u32 *)&poly->r0 = src->rgb;
            *(u32 *)&poly->r1 = next->rgb;
            *(u32 *)&poly->r2 = src[16].rgb;
            *(u32 *)&poly->r3 = next[16].rgb;
            poly->len = 8;
            poly->code = 0x38;
            *(u32 *)&poly->x0 = src->xy;
            *(u32 *)&poly->x1 = next->xy;
            *(u32 *)&poly->x2 = src[16].xy;
            *(u32 *)&poly->x3 = next[16].xy;

            mesh_addPrim(ot, poly);
            poly++;
            src++;
            j++;
        } while (j < 16);
        i++;
    } while (i < 11);

    D_800EC414 = poly;
}
