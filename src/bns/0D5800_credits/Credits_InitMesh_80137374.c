#include "ctx.h"

typedef struct {
    s16 x;
    s16 y;
    s32 rgb;                            // vertex colour word (Credits_UpdateMeshColours_8013748C)
} Foo;

extern void *Mem_Smalloc_8008C17C(s32);
extern s32 func_8002FC40(s32);
extern s32 func_8002FB70(s32);
extern Foo *D_80138568_mesh;

void Credits_InitMesh_80137374(void) {
    Foo *p;
    s32 i;
    s32 j;
    s32 base;
    s32 ang;
    s32 r;

    D_80138568_mesh = (Foo *)Mem_Smalloc_8008C17C(0x600);
    p = D_80138568_mesh;
    base = 0;
    i = 0;
    do {
        j = 0;
        ang = base;
        do {
            r = (i * i * 300) / 144;
            p->x = ((func_8002FC40(ang) * r) >> 12) + 0xC0;
            p->y = ((func_8002FB70(ang) * r) >> 12) + 0x78;
            p->rgb = 0;
            ang += 0x100;
            j++;
            p++;
        } while (j < 16);
        i++;
        base += 0x80;
    } while (i < 12);
}
