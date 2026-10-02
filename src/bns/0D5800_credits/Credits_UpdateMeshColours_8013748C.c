#include "ctx.h"
#include "game.h"

typedef struct Cell {
    s32 xy;                             // packed screen x/y (Credits_InitMesh_80137374)
    union {
        u32 w;
        u8 b[4];
    } col;
} Cell;

extern Cell *D_80138568_mesh;
extern Game D_800EC410_game;
extern s32 func_8002FB70(s32);

void Credits_UpdateMeshColours_8013748C(void) {
    Cell *p;
    Cell *c;
    Cell *l;
    Cell *r;
    s32 i;
    s32 x;
    s32 v;
    s32 f;

    i = 12;
    p = D_80138568_mesh + 0xB0;
    f = D_800EC410_game.gameMode == 0x1E;
    do {
        x = 0;
        do {
            r = (x == 15) ? p - 15 : p + 1;
            l = (x == 0) ? p + 15 : p - 1;
            if (!f) {
                p->col.b[0] = ((r - 16)->col.b[0] + (l - 16)->col.b[0] + ((p - 16)->col.b[0] * 2)) >> 2;
                p->col.b[1] = ((r - 16)->col.b[1] + (l - 16)->col.b[1] + ((p - 16)->col.b[1] * 2)) >> 2;
                p->col.b[2] = ((r - 16)->col.b[2] + (l - 16)->col.b[2] + ((p - 16)->col.b[2] * 2)) >> 2;
            } else {
                p->col.b[0] = ((r - 16)->col.b[0] + (l - 16)->col.b[0] + ((p - 16)->col.b[0] * 2)) >> 4;
                p->col.b[1] = ((r - 16)->col.b[1] + (l - 16)->col.b[1] + ((p - 16)->col.b[1] * 2)) >> 3;
                p->col.b[2] = ((r - 16)->col.b[2] + (l - 16)->col.b[2] + ((p - 16)->col.b[2] * 2)) >> 2;
            }
            p++;
            x++;
        } while (x < 16);
        i--;
        p -= 32;
    } while (i >= 2);

    p = D_80138568_mesh;
    c = p + 15;
    i = 15;
    do {
        c->col.w = 0;
        i--;
        c--;
    } while (i >= 0);

    if (D_800EC410_game.frame & 0xFF) {
        v = D_800EC410_game.frame << 5;
        for (i = 0; i < 16; i++) {
            p[i].col.w += (((func_8002FB70(v + (i << 8)) + 0x1000) >> 6) & 0xFF) << 8;
        }
        v = (D_800EC410_game.frame << 5) + 0x555;
        for (i = 0; i < 16; i++) {
            p[i].col.w += ((func_8002FB70(v + (i << 8)) + 0x1000) >> 6) & 0xFF;
        }
        v = (D_800EC410_game.frame << 5) + 0xAAA;
        for (i = 0; i < 16; i++) {
            p[i].col.w += ((((func_8002FB70(v + (i << 8)) + 0x1000) >> 6) & 0xFF) << 16);
        }
    }
}
