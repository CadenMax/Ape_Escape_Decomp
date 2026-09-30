#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Vec3s16 {
    s16 x;
    s16 y;
    s16 z;
} Vec3s16;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;
extern s32 func_8002FB70(s32);
extern s32 func_8002FC40(s32);
extern void RoomObj_MoveRiders_8008AB4C(RoomObj *, Vec3s16 *, s16);
extern void RoomObj_RotateRiders_8008AC90(RoomObj *, Vec3s16 *, s16);
extern s32 RoomObj_SpinModel_8008B140(RoomObj *);
extern void func_8002FCE0(SVECTOR *, s32);
extern s16 RoomObj_AreaMask_80088ACC(RoomObj *);
extern void RoomObj_StepSpin_8008B308(RoomObj *);

s32 RoomObjKind03_Orbit_800896D0(RoomObj *a, s16 id) {
    SVECTOR sp10;
    Vec3s16 sp18;
    s16 type;
    s16 kind;
    s16 cx, cy, cz;
    s16 nx, ny, nz;
    s32 ang;
    s32 ang2;
    s16 c;
    s32 d;

    type = a->kind & 0xFF;
    kind = a->kind & 0xF00;
    if (a->unk22 < 0) {
        cx = a->x;
        cy = a->y;
        cz = a->z;
    } else {
        cx = D_800EC410_game.roomObjs[a->unk22].x;
        cy = D_800EC410_game.roomObjs[a->unk22].y;
        cz = D_800EC410_game.roomObjs[a->unk22].z;
    }
    ang = (a->phase << 12) / a->unk1C;
    if (type == 5) {
        ang2 = (a->unk32 << 12) / a->unk34;
    }
    if (kind == 0x100) {
        nx = cx + a->radius * func_8002FB70(ang) / 4096;
        if (type == 5) {
            d = func_8002FB70(ang2) / 32 - 0x80;
            ny = cy + d;
        } else {
            ny = cy;
        }
        nz = cz + a->radius * func_8002FC40(ang) / 4096;
    } else if (kind == 0x200) {
        nx = cx;
        ny = cy + a->radius * func_8002FC40(ang) / 4096;
        nz = cz + a->radius * func_8002FB70(ang) / 4096;
    } else {
        nx = cx + a->radius * func_8002FC40(ang) / 4096;
        ny = cy + a->radius * func_8002FB70(ang) / 4096;
        nz = cz;
    }
    sp18.x = nx - a->x;
    sp18.y = ny - a->y;
    sp18.z = nz - a->z;
    RoomObj_MoveRiders_8008AB4C(a, &sp18, id);
    sp18.x = nx;
    sp18.y = ny;
    sp18.z = nz;
    RoomObj_RotateRiders_8008AC90(a, &sp18, id);
    if (a->model >= 0) {
        if (kind == 0x100) {
            D_800B4E24_roomModels[a->model].posX = nx;
            D_800B4E24_roomModels[a->model].posZ = nz;
        } else if (kind == 0x200) {
            D_800B4E24_roomModels[a->model].posY = ny;
            D_800B4E24_roomModels[a->model].posZ = nz;
        } else {
            D_800B4E24_roomModels[a->model].posX = nx;
            D_800B4E24_roomModels[a->model].posY = ny;
        }
        if (type == 4) {
            D_800B4E24_roomModels[a->model].posY -= a->sizeY;
        }
        if (RoomObj_SpinModel_8008B140(a) == 0 && kind == 0x100 && type == 3) {
            sp10.vx = 0;
            sp10.vy = ang;
            sp10.vz = 0;
            func_8002FCE0(&sp10, D_800B4E24_roomModels[a->model].mtx);
        }
    }
    if (kind == 0x100) {
        a->x = nx;
        a->z = nz;
    } else if (kind == 0x200) {
        a->y = ny;
        a->z = nz;
    } else {
        a->x = nx;
        a->y = ny;
    }
    a->areaMask = RoomObj_AreaMask_80088ACC(a);
    RoomObj_StepSpin_8008B308(a);
    if ((a->kind & 0xF000) == 0) {
        c = a->phase + 1;
        a->phase = c;
        if (a->unk1C < c) {
            a->phase = c - a->unk1C;
        }
        if (type == 5) {
            c = a->unk32 + 1;
            a->unk32 = c;
            if (a->unk34 < c) {
                a->unk32 = c - a->unk34;
            }
        }
    } else {
        c = a->phase - 1;
        a->phase = c;
        if (c < 0) {
            a->phase = c + a->unk1C;
        }
        if (type == 5) {
            c = a->unk32 - 1;
            a->unk32 = c;
            if (c < 0) {
                a->unk32 = c + a->unk34;
            }
        }
    }
    return 0;
}
