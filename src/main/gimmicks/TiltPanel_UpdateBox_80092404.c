#include "ctx.h"
#include "player.h"

typedef struct {
    u8 pad0[0x8];
    u16 dir;                            // direction 0-7
    u8 padA[0x10 - 0xA];
    s16 unk10;
    u8 pad12[0x16 - 0x12];
    s16 angle;                          // 0x16 SpawnEntry.count slot; here the tilt angle (RoomModel_RotateByDir_80091CE4 angle), clamped to angleMax
} Arg;

typedef struct {
    s16 x;                              // 0x00 RoomObj.x
    s16 y;                              // 0x02 RoomObj.y
    s16 z;                              // 0x04 RoomObj.z
    s16 sizeX;                          // 0x06 RoomObj.sizeX
    s16 sizeY;                          // 0x08 RoomObj.sizeY
    s16 sizeZ;                          // 0x0A RoomObj.sizeZ
    u8 padC[0x14 - 0xC];
    s16 colFlags;                       // 0x14 RoomObj.colFlags
    u8 pad16[0x24 - 0x16];
    s16 baseX;                          // 0x24 RoomObj.baseX
    s16 baseY;                          // 0x26 RoomObj.baseY
    s16 baseZ;                          // 0x28 RoomObj.baseZ
    u8 pad2A[0x32 - 0x2A];
    s16 unk32;
    s16 unk34;
    s16 unk36;
} Thing;

extern Player D_800EC2A0_player;
extern s32 func_8002FB70(s32);
extern s32 func_8002FC40(s32);
extern s32 Ground_GetHeight_80043420(s32, s32, s32);

s32 TiltPanel_UpdateBox_80092404(Arg *a, Thing *t) {
    s32 hit;
    s32 h;
    s32 w;
    s32 ret;
    s32 v;
    Player *c;
    Player *c2;
    s16 r;
    s32 unused[2];

    // t->unk32/34/36 hold the sizeX/sizeY/sizeZ backup that TiltPanel_Init_80092090 copies there
    hit = 0;
    if ((u16)(a->dir - 4) < 4) {
        if ((u16)(a->dir - 6) < 2) {
            do {
            h = t->unk36 * (func_8002FC40(a->angle) << 1) / 4096;
            } while (0);
            v = func_8002FB70(a->angle);
            w = t->unk36 * (v << 1) / 8192;
        } else {
            h = t->unk36 * (func_8002FB70(a->angle) << 1) / 4096;
            v = func_8002FC40(a->angle);
            w = t->unk36 * (v << 1) / 8192;
        }
        if (t->unk34 - 0x20 < h || w < 0x40) {
                        w = a->unk10;
            ret = 0;
            if (t->y - 0x10 >= D_800EC2A0_player.posY && D_800EC2A0_player.posY >= t->y - h + 0x20) {
                if ((D_800EC2A0_player.posX - t->x >= 0 ? D_800EC2A0_player.posX - t->x : t->x - D_800EC2A0_player.posX) < t->sizeX) {
                    if ((D_800EC2A0_player.posZ - t->z >= 0 ? D_800EC2A0_player.posZ - t->z : t->z - D_800EC2A0_player.posZ) < t->sizeZ + D_800EC2A0_player.radius) {
                        hit = 1;
                    }
                }
            }
            h = t->unk34;
        } else {
            ret = 0;
            if (h < 0x40) {
                h = a->unk10 * 2;
                w = t->unk36;
            } else {
                ret = 0x2000;
            }
        }
        t->sizeZ = w;
        t->sizeY = h;
    } else if ((u16)a->dir < 4) {
        if ((u16)(a->dir - 2) < 2) {
            h = t->unk32 * (func_8002FC40(a->angle) << 1) / 4096;
            v = func_8002FB70(a->angle);
            w = t->unk32 * (v << 1) / 8192;
        } else {
            h = t->unk32 * (func_8002FB70(a->angle) << 1) / 4096;
            v = func_8002FC40(a->angle);
            w = t->unk32 * (v << 1) / 8192;
        }
        if (t->unk34 - 0x20 < h || w < 0x40) {
                        w = a->unk10;
            ret = 0;
            if (t->y - 0x10 >= D_800EC2A0_player.posY && D_800EC2A0_player.posY >= t->y - h + 0x20) {
                if ((D_800EC2A0_player.posZ - t->z >= 0 ? D_800EC2A0_player.posZ - t->z : t->z - D_800EC2A0_player.posZ) < t->sizeZ) {
                    if ((D_800EC2A0_player.posX - t->x >= 0 ? D_800EC2A0_player.posX - t->x : t->x - D_800EC2A0_player.posX) < t->sizeX + D_800EC2A0_player.radius) {
                        hit = 1;
                    }
                }
            }
            h = t->unk34;
        } else {
            ret = 0;
            if (h < 0x40) {
                h = a->unk10 * 2;
                w = t->unk32;
            } else {
                ret = 0x2000;
            }
        }
        t->sizeX = w;
        t->sizeY = h;
    }
    if (a->angle < 0x200 && hit == 0 && ret == 0x2000) {
        t->colFlags = 0xE;
    } else {
        t->colFlags = 6;
    }
    t->y = t->baseY;
    switch ((s16)a->dir) {
    case 6:
        t->z = r = t->baseZ - (t->unk36 - w);
        if (ret == 0x2000) {
            ret = 0x2055;
            t->y -= a->unk10 * 2;
            break;
        }
        if (hit) {
            { s32 k = t->sizeZ; k += D_800EC2A0_player.radius; D_800EC2A0_player.posZ = r - k; }
        }
        break;
    case 5:
        t->z = t->baseZ - (t->unk36 - w);
        t->y -= t->unk34 - h;
        if (ret == 0x2000) {
            ret = 0x2057;
        }
        break;
    case 7:
        t->z = r = t->baseZ + (t->unk36 - w);
        if (ret == 0x2000) {
            ret = 0x2057;
            t->y -= a->unk10 * 2;
            break;
        }
        if (hit) {
            D_800EC2A0_player.posZ = t->sizeZ + D_800EC2A0_player.radius + r;
        }
        break;
    case 4:
        t->z = t->baseZ + (t->unk36 - w);
        t->y -= t->unk34 - h;
        if (ret == 0x2000) {
            ret = 0x2055;
        }
        break;
    case 3:
        t->x = r = t->baseX - (t->unk32 - w);
        if (ret == 0x2000) {
            ret = 0x2058;
            t->y -= a->unk10 * 2;
            break;
        }
        if (hit) {
            D_800EC2A0_player.posX -= (t->sizeX + D_800EC2A0_player.radius) - (D_800EC2A0_player.posX - r);
        }
        break;
    case 0:
        t->x = t->baseX + (t->unk32 - w);
        t->y -= t->unk34 - h;
        if (ret == 0x2000) {
            ret = 0x2058;
        }
        break;
    case 2:
        t->x = r = t->baseX + (t->unk32 - w);
        if (ret == 0x2000) {
            ret = 0x2056;
            t->y -= a->unk10 * 2;
            break;
        }
        if (hit) {
            D_800EC2A0_player.posX += (t->sizeX + D_800EC2A0_player.radius) - (r - D_800EC2A0_player.posX);
        }
        break;
    case 1:
        t->x = t->baseX - (t->unk32 - w);
        t->y -= t->unk34 - h;
        if (ret == 0x2000) {
            ret = 0x2056;
        }
        break;
    }
    if ((D_800EC2A0_player.posX - t->x >= 0 ? D_800EC2A0_player.posX - t->x : t->x - D_800EC2A0_player.posX) < t->sizeX &&
        (D_800EC2A0_player.posZ - t->z >= 0 ? D_800EC2A0_player.posZ - t->z : t->z - D_800EC2A0_player.posZ) < t->sizeZ) {
        c2 = &D_800EC2A0_player;
        v = Ground_GetHeight_80043420(c2->posX, c2->posY + c2->moveY, c2->posZ);
        if (v < c2->posY + c2->moveY) {
            c2->posY = v;
        }
    }
    return ret;
}
