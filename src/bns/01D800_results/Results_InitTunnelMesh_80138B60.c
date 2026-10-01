#include "ctx.h"

typedef struct {
    s16 x;
    s16 y;
    s32 z;
} Unk80139E78;

extern Unk80139E78 *D_80139E78_tunnelMesh;
extern void *Mem_Smalloc_8008C17C(s32);
extern s32 func_8002FC40(s32);
extern s32 func_8002FB70(s32);

void Results_InitTunnelMesh_80138B60(void) {
    Unk80139E78 *p;
    s32 i;
    s32 j;
    s32 base;
    s32 r;

    D_80139E78_tunnelMesh = (Unk80139E78 *)Mem_Smalloc_8008C17C(0x600);
    p = D_80139E78_tunnelMesh;
    base = 0;
    for (i = 0; i < 12; i++) {
        for (j = 0; j < 16; j++) {
            r = (i * i * 300) / 144;
            p->x = ((func_8002FC40(base + (j << 8)) * r) >> 12) + 0xC0;
            p->y = ((func_8002FB70(base + (j << 8)) * r) >> 12) + 0x78;
            p->z = 0;
            p++;
        }
        base += 0x80;
    }
}
