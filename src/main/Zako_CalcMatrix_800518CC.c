#include "ctx.h"
#include "zako.h"

extern s8 D_800E78AE_zakoSize;

extern void Matrix_FromDir_8001486C(SVECTOR *, MATRIX *);
extern void Matrix_FromDirXZ_80014824(SVECTOR *, MATRIX *);
extern void func_80030FC0(SVECTOR *, MATRIX *);
extern void func_80030E80(MATRIX *, VECTOR *);

void Zako_CalcMatrix_800518CC(Zako *z) {
    SVECTOR rot;
    VECTOR scale;
    VECTOR squash;
    s32 mode;
    s32 sz;
    u8 size;

    mode = (z->flags.w >> 22) & 3;
    if (mode == 0) {
        Matrix_FromDirXZ_80014824(&z->dir, (MATRIX *)z->boneMats);
    } else if (mode == 1) {
        rot.vx = z->rotX;
        rot.vy = (0x1C00 - z->heading) % 4096;
        rot.vz = z->rotZ;
        func_80030FC0(&rot, (MATRIX *)z->boneMats);
    } else {
        Matrix_FromDir_8001486C(&z->dir, (MATRIX *)z->boneMats);
    }

    size = z->size;
    if (size != 0xA || D_800E78AE_zakoSize != 0) {
        if (size == 0xFF) {
            scale.vx = z->scaleX;
            scale.vy = z->scaleY;
            scale.vz = z->scaleZ;
        } else {
            sz = D_800E78AE_zakoSize;
            if (sz == 0) {
                sz = z->size;
            }
            scale.vz = (sz << 12) / 10;
            scale.vy = scale.vz;
            scale.vx = scale.vz;
        }
        func_80030E80((MATRIX *)z->boneMats, &scale);
    }

    if ((u8)z->flags.w >> 7) {
        squash.vz = 0x14CC;
        squash.vx = 0x14CC;
        squash.vy = 0x600;
        func_80030E80((MATRIX *)z->boneMats, &squash);
    }
}
