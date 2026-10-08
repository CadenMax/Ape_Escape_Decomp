#include "ctx.h"

typedef struct {
    u8 pad0[0x16];
    u16 primCount;                      // prims in the list
} Hdr;

typedef struct {
    u8 unk0;
    u8 len;                             // prim length in words
    u8 unk2;
    u8 code;                            // GPU code (0x2C FT4, 0x3C GT4)
    u8 pad4[8];
    s32 uv0;                            // UV word 0 copied to the packet
    s32 uv1;                            // UV word 1 copied to the packet
    u16 uv2;                            // UV word 2 copied to the packet
    u16 uv3;                            // UV word 3 copied to the packet
    u8 ci0;                             // colour index of vertex 0
    u8 ci1;                             // colour index of vertex 1
    u8 ci2;                             // colour index of vertex 2
    u8 ci3;                             // colour index of vertex 3
} Prim;

typedef struct {
    Hdr *model;                         // model header
    s32 *colours;                       // colour words, indexed by the prim's colour indices
    Prim *prims;                        // prim list
} Obj;

typedef struct {
    s32 tag;
    s32 rgb0;                           // POLY_FT4 +4 colour word (existing name xy0 is wrong)
    s32 pad8;
    s32 uv0;
    s32 xy1;
    s32 uv1;
    s32 xy2;
    u16 uv2;
    u16 pad1E;
    s32 pad20;
    u16 uv3;
} OutA;

typedef struct {
    s32 tag;
    s32 rgb0;                           // POLY_GT4 colour word (existing name xy0 is wrong)
    s32 pad8;
    s32 uv0;
    s32 rgb1;                           // POLY_GT4 colour word (existing name xy1 is wrong)
    s32 pad14;
    s32 uv1;
    s32 rgb2;                           // POLY_GT4 colour word (existing name xy2 is wrong)
    s32 pad20;
    u16 uv2;
    u16 pad26;
    s32 rgb3;                           // POLY_GT4 colour word (existing name xy3 is wrong)
    s32 pad2C;
    u16 uv3;
} OutB;

// Finds the n-th prim with code `code` (0x2C FT4 or 0x3C GT4) in the model's prim list and copies its colour words (from obj->colours by the prim's colour indices) and uv words into a GPU packet; returns 1 if found. No callers.
s32 Model_CopyNthFace_80015F90(Obj *obj, void *pkt, s32 code, s32 n) {
    s32 k;
    s32 i;
    Prim *p;
    s32 cnt;
    s32 *v;

    k = 0;
    p = obj->prims;
    cnt = obj->model->primCount;
    v = obj->colours;
    for (i = 0; i < cnt; i++) {
        if (p->code == code) {
            if (k == n) {
                switch (code & 0xFC) {
                case 0x2C:
                    ((OutA *)pkt)->rgb0 = v[p->ci0];
                    ((OutA *)pkt)->uv0 = p->uv0;
                    ((OutA *)pkt)->uv1 = p->uv1;
                    ((OutA *)pkt)->uv2 = p->uv2;
                    ((OutA *)pkt)->uv3 = p->uv3;
                    return 1;
                case 0x3C:
                    ((OutB *)pkt)->rgb0 = v[p->ci0];
                    ((OutB *)pkt)->rgb1 = v[p->ci1];
                    ((OutB *)pkt)->rgb2 = v[p->ci2];
                    ((OutB *)pkt)->rgb3 = v[p->ci3];
                    ((OutB *)pkt)->uv0 = p->uv0;
                    ((OutB *)pkt)->uv1 = p->uv1;
                    ((OutB *)pkt)->uv2 = p->uv2;
                    ((OutB *)pkt)->uv3 = p->uv3;
                    return 1;
                }
                return 0;
            }
            k++;
        }
        p = (Prim *)((u8 *)p + p->len * 4);
    }
    return 0;
}
