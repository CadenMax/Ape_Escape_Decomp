#include "ctx.h"

typedef struct {
    s16 x;
    s16 y;
    s32 rgb;                            // point colour (PolyG4 colour word)
} MeshPoint;

extern void *Mem_Smalloc_8008C17C(int);
extern int rcos(int);
extern int rsin(int);
extern MeshPoint *D_8013BA38_tunnelMesh;

void Briefing_InitTunnelMesh_8013A82C(void) {
    MeshPoint *p;
    s32 i;
    s32 j;
    s32 ang;
    s32 base;
    s32 r;

    D_8013BA38_tunnelMesh = (MeshPoint *)Mem_Smalloc_8008C17C(0x600);
    p = D_8013BA38_tunnelMesh;
    base = 0;
    for (i = 0; i < 12; i++) {
        for (j = 0, ang = base; j < 16; j++) {
            r = (i * i * 300) / 144;
            p->x = ((rcos(ang) * r) >> 12) + 0xC0;
            p->y = ((rsin(ang) * r) >> 12) + 0x78;
            p->rgb = 0;
            ang += 0x100;
            p++;
        }
        base += 0x80;
    }
}
