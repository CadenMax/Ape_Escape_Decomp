#include "ctx.h"

typedef struct {
    u8 data[0x28];
} Prim28;

typedef struct {
    u8 data[0x18];
} Hdr18;

typedef struct {
    Prim28 p[17];
    u8 pad[0x2F8 - 17 * 0x28];
} Row;

typedef struct {
    Hdr18 hdr[2];
    Row rows[2];
    u8 pad[0x2C5C - 0x30 - 0x2F8 * 2];
    u8 unk2C5C;
    u8 unk2C5D;
    u8 unk2C5E;
    u8 unk2C5F;
} Obj;

typedef struct {
    u8 pad[0x84];
    u8 unk84;
} Ctx;

extern void Banana_DispAddPrim_8010141C(Ctx *, void *, s32);

void Banana_CaptionDraw_80106CC8(Obj *self, Ctx *disp) {
    s32 i;
    s32 j;

    switch (self->unk2C5C) {
    case 0:
        for (i = 0; ; i++) {
            if (i >= self->unk2C5D) goto end;
            Banana_DispAddPrim_8010141C(disp, &self->rows[disp->unk84].p[i], 0);
        }
    case 1:
        for (j = 0; ; j++) {
            if (j >= self->unk2C5F) goto end;
            Banana_DispAddPrim_8010141C(disp, &self->rows[disp->unk84].p[j], 0);
        }
    }
end:
    Banana_DispAddPrim_8010141C(disp, &self->hdr[disp->unk84], 0);
}
