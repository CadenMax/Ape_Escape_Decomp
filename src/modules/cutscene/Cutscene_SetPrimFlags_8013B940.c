#include "ctx.h"

typedef struct Prim {
    u8 unk0;
    u8 words;                           // prim length in words (next prim = p + words * 4 bytes)
    u8 unk2;
    u8 code;                            // GPU command code byte: bit 1 semi-trans, bit 0 shade-tex (LIBGPU.H setSemiTrans/setShadeTex), bit 2 textured (gates the tpage write)
    u8 unk4[14];
    u16 tpage;                          // texture page word (textured prims)
} Prim;

typedef struct PrimSet {
    u8 semiTrans;                       // value for GPU code bit 1 (setSemiTrans)
    u8 shadeTex;                        // value for GPU code bit 0 (setShadeTex)
    u8 abr;                             // semi-transparency rate: tpage bits 5-6 (and prim byte 2 bits 3-4)
    u8 mask;                            // which fields to set: 1 = semiTrans, 2 = abr, 4 = shadeTex
} PrimSet;

s32 Cutscene_SetPrimFlags_8013B940(Prim *prims, s32 n, PrimSet *flags) {
    s32 i;
    Prim *p;

    p = prims;
    i = 0;

    if (n > 0) {
        do {
            if (flags->mask & 1) {
                p->code = (p->code & 0xFD) | (flags->semiTrans << 1);
            }

            if (flags->mask & 2) {
                p->unk2 = (p->unk2 & 0xE7) | (flags->abr << 3);

                if (p->code & 4) {
                    p->tpage = (p->tpage & 0xFF9F) | (flags->abr << 5);
                }
            }

            if (flags->mask & 4) {
                p->code = flags->shadeTex | (p->code & 0xFE);
            }

            i++;
            p = (Prim *)((u8 *)p + p->words * 4);
        } while (i < n);
    }

    return 0;
}
