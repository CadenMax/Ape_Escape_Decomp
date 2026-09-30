#include "ctx.h"
#include "zako.h"

extern s8 D_800E78AE;

extern void Matrix_FromDir_8001486C(SVECTOR *, MATRIX *);
extern void Matrix_FromDirXZ_80014824(SVECTOR *, MATRIX *);
extern void func_80030FC0(SVECTOR *, MATRIX *);
extern void func_80030E80(MATRIX *, VECTOR *);

void Zako_CalcMatrix_800518CC(Zako *arg0) {
    SVECTOR sp10;
    VECTOR sp18;
    VECTOR sp28;
    s32 temp;
    s32 val;
    u8 c8;

    temp = (arg0->flags.w >> 22) & 3;
    if (temp == 0) {
        Matrix_FromDirXZ_80014824(&arg0->dir, (MATRIX *)arg0->boneMats);
    } else if (temp == 1) {
        sp10.vx = arg0->rotX;
        sp10.vy = (0x1C00 - arg0->heading) % 4096;
        sp10.vz = arg0->rotZ;
        func_80030FC0(&sp10, (MATRIX *)arg0->boneMats);
    } else {
        Matrix_FromDir_8001486C(&arg0->dir, (MATRIX *)arg0->boneMats);
    }

    c8 = arg0->size;
    if (c8 != 0xA || D_800E78AE != 0) {
        if (c8 == 0xFF) {
            sp18.vx = arg0->scaleX;
            sp18.vy = arg0->scaleY;
            sp18.vz = arg0->scaleZ;
        } else {
            val = D_800E78AE;
            if (val == 0) {
                val = arg0->size;
            }
            sp18.vz = (val << 12) / 10;
            sp18.vy = sp18.vz;
            sp18.vx = sp18.vz;
        }
        func_80030E80((MATRIX *)arg0->boneMats, &sp18);
    }

    if ((u8)arg0->flags.w >> 7) {
        sp28.vz = 0x14CC;
        sp28.vx = 0x14CC;
        sp28.vy = 0x600;
        func_80030E80((MATRIX *)arg0->boneMats, &sp28);
    }
}
