#include "ctx.h"
#include "roomgrid.h"
#include "game.h"

typedef struct Scr3F0 {
    s16 source;                         // 0x00 -1 no floor node or room object found (Ground_GetHeight_80043420 resets it; it is left as 0/1 when the heightmap beats the one found), 0 floor node, 1 room object (Ground_FindFloor_8004D8E0)
    s16 index;                          // 0x02 index of the room object or grid node
    s16 shape;                          // 0x04 shape word
    s16 kind;                           // 0x06 RoomObj.kind; 0 for a floor node or the heightmap
    u16 colFlags;                       // 0x08 colFlags of the room object / floor node; for source -1 the heightmap cell word >> 16, bits 0-4 cleared when the point is above the ground (Ground_GetHeight_80043420)
    s16 surface;                        // 0x0A surface code
    s16 slopeX;                         // 0x0C ground slope along x
    s16 slopeZ;                         // 0x0E ground slope along z
} Scr3F0;

extern Game D_800EC410_game;
extern s32 Ground_FindFloor_8004D8E0(s32 x, s32 y, s32 z);

s16 Ground_GetHeight_80043420(s32 x, s32 y, s32 z) {
    Scr3F0 *p = (Scr3F0 *)0x1F8003F0;
    s16 nrm[2];
    s32 h[5];
    s16 res;
    s32 ax;
    u16 w;
    u16 d;
    u16 fx;
    u16 fz;
    s16 cx;
    s16 cz;
    u32 type;
    u32 cell;
    s32 i;
    s32 v;

    res = 0x4000;
    p->source = -1;
    p->index = 0;
    p->shape = 0;
    p->kind = 0;
    p->surface = 0;
    p->colFlags = 0;
    p->slopeZ = 0;
    p->slopeX = 0;

    if (!(*(u32 *)D_800EC410_game.roomHeader & 2)) {
        w = D_800EC060_roomGrid.w;
        d = D_800EC060_roomGrid.d;
        ax = x + (w << 8);
        cx = ax >> 9;
        cz = (z + (d << 8)) >> 9;
        if (cx >= w || cz >= d || cx < 0 || cz < 0) {
            return 0;
        }

        { s32 tx = ax & 0x1FF; s32 tz;
        fx = tx;
        cell = D_800EC060_roomGrid.cells[cz * w + cx];
        tz = (z + (D_800EC060_roomGrid.d << 8)) & 0x1FF;
        fz = tz;
        type = ((tx < tz) << 1) | (0x200 - tx < tz); }
        p->colFlags = cell >> 16;

        if ((cell >> 11) & 1) {
            type |= 0x80 | ((cell >> 8) & 0x70);
        }

        i = (w + 1) * cz + cx;
        h[0] = D_800EC060_roomGrid.heights[i];
        h[1] = D_800EC060_roomGrid.heights[i + 1];
        i += 1 + w;
        h[2] = D_800EC060_roomGrid.heights[i];
        h[3] = D_800EC060_roomGrid.heights[i + 1];
        h[4] = D_800EC060_roomGrid.heights[(w + 1) * (D_800EC060_roomGrid.d + 1) + cz * w + cx];

        switch (type) {
        case 0:
        case 0x90:
        case 0xA0:
            nrm[0] = h[1] - h[0];
            nrm[1] = (h[4] - nrm[0] / 2 - h[0]) * 2;
            res = h[0] + fx * nrm[0] / 512 + fz * nrm[1] / 512;
            break;
        case 1:
        case 0xA1:
        case 0xB1:
            nrm[1] = h[3] - h[1];
            nrm[0] = (h[1] + nrm[1] / 2 - h[4]) * 2;
            res = h[1] + -nrm[0] * (0x200 - fx) / 512;
            res += fz * nrm[1] / 512;
            break;
        case 2:
        case 0x92:
        case 0xC2:
            nrm[1] = h[2] - h[0];
            nrm[0] = (h[4] - h[0] - nrm[1] / 2) * 2;
            res = h[0] + fx * nrm[0] / 512 + fz * nrm[1] / 512;
            break;
        case 3:
        case 0xB3:
        case 0xC3:
            nrm[0] = h[3] - h[2];
            nrm[1] = (h[2] + nrm[0] / 2 - h[4]) * 2;
            res = h[2] + fx * nrm[0] / 512 + -nrm[1] * (0x200 - fz) / 512;
            break;
        default:
            res = 0x4000;
            nrm[0] = 0;
            nrm[1] = 0;
            break;
        }
    }

    if (y < res) {
        v = (s16)Ground_FindFloor_8004D8E0(x, y, z);
    } else {
        v = (s16)Ground_FindFloor_8004D8E0(x, res, z);
    }

    if (res < v) {
        p->slopeX = nrm[0];
        p->slopeZ = nrm[1];

        if (y < res) {
            p->colFlags &= 0xFFE0;
        }

        return res;
    }

    if (y < v) {
        p->colFlags &= 0xFFE0;
    }

    return v;
}
