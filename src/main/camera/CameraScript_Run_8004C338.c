#include "ctx.h"
#include "camera.h"

typedef struct {
    u8 pad0[0x260];
    s16 cameraEyeX;                     // Game.cameraEye.vx (gameHi + 0x260 = game + 0x8260)
    s16 pad262;
    s16 cameraEyeZ;                     // Game.cameraEye.vz (game + 0x8264)
} Unk4410;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Vec3;

extern CameraCtl D_800E6990_cameraCtl;
extern Unk4410 D_800F4410_gameHi;
extern Vec3 D_800F4670_cameraEye;
extern char D_800A4DE4_strCameraScriptError[];

extern void func_800A3800(char *, s32);
extern void CameraScript_Event_8004BA2C(s32);
extern void Camera_GetAimPoint_8004B914(CameraActor *, s32, SVECTOR *);
extern void Camera_GetAimDir_8004B8A0(CameraActor *, s32, SVECTOR *);
extern void func_80030200(SVECTOR *, SVECTOR *);
extern s32 Math_AngleXZ_80046360(s32, s32);
extern s32 func_8002FC40(s32);
extern s32 func_8002FB70(s32);
extern void Camera_Free_800472B0(s32);
extern s32 Camera_ResetFollowToEye_80049534(void);

// Camera-script interpreter: an unknown opcode prints "camera script error!!
// ..(%d)" (D_800A4DE4_strCameraScriptError). Runs 16-bit opcodes from o->script (o->timer nonzero
// pauses it). Opcode 22 <n> calls CameraScript_Event_8004BA2C(n), whose case 2 leaves the
// stage (exit reason 0x13, then 0x14 and 8 -> results), so reaching a stage's
// exit/goal runs through a camera script.
void CameraScript_Run_8004C338(CameraActor *o) {
    SVECTOR p10;
    SVECTOR d;
    SVECTOR p20;
    SVECTOR p28;
    SVECTOR p30;
    SVECTOR p38;
    s16 *pc;
    s16 *scr;
    s32 done;
    s16 op;
    s32 n;
    s32 a;
    s32 r;
    s16 v1, v2, v3, v4, v5, v6, v7, v8, v9;
    s32 n2;
    s32 k;

    done = 0;
    scr = (s16 *)0x1F800000;
    if (o->script == 0 || o->timer != 0) {
        return;
    }
    pc = o->script;
    do {
        op = *(u16 *)pc;
        pc++;
        k = op;
        switch (k) {
        default:
            func_800A3800(D_800A4DE4_strCameraScriptError, k);
            done = 1;
            break;
        case 1:
            done = 1;
            pc = (s16 *)((u8 *)pc + *pc);
            break;
        case 10:
            o->aim = 0;
            o->aimUp = 0;
            o->aimFwd = 0;
            break;
        case 11:
            o->aim = 1;
            o->aimUp = 0;
            o->aimFwd = 0;
            break;
        case 12:
            o->aim = 2;
            o->aimUp = 0;
            o->aimFwd = 0;
            break;
        case 13:
            o->aimFwd = *pc++;
            o->aimUp = *pc++;
            break;
        case 14:
            o->unk92 = 0;
            break;
        case 15:
            o->unk92 = 1;
            break;
        case 22:
            a = *pc++;
            o->script = pc;
            CameraScript_Event_8004BA2C(a);
            pc = o->script;
            break;
        case 3:
            v1 = *pc++;
            D_800E6990_cameraCtl.useEyeY = 1;
            D_800E6990_cameraCtl.eyeYOverride = v1;
            break;
        case 4:
            v2 = *pc++;
            D_800E6990_cameraCtl.useDist = 1;
            D_800E6990_cameraCtl.distOverride = v2;
            break;
        case 21:
            scr[0] += *pc++;
            scr[1] += *pc++;
            scr[2] += *pc++;
            break;
        case 26:
            a = *pc;
            Camera_GetAimPoint_8004B914(o, o->aim, &p10);
            d.vy = 0;
            d.vx = D_800F4410_gameHi.cameraEyeX - p10.vx;
            d.vz = D_800F4410_gameHi.cameraEyeZ - p10.vz;
            func_80030200(&d, &d);
            r = Math_AngleXZ_80046360(d.vx, d.vz);
            pc++;
            if (o->aim == 0) {
                o->yaw = r;
                o->dist = a;
            }
            o->eye.vx = p10.vx + (d.vx * a >> 12);
            o->eye.vy = p10.vy + *pc;
            o->eye.vz = p10.vz + (d.vz * a >> 12);
            o->at = p10;
            pc++;
            break;
        case 16:
            a = (*pc++ << 12) / 360;
            n = *pc;
            // volatile: schedules the o->aim load ahead of the *pc load; needed for the byte match
            Camera_GetAimPoint_8004B914(o, *(volatile u8 *)&o->aim, &p20);
            Camera_GetAimDir_8004B8A0(o, o->aim, &p28);
            pc++;
            r = Math_AngleXZ_80046360(p28.vx, p28.vz);
            n2 = a + 0x1000;
            a = (r + n2) % 4096;
            if (o->aim == 0) {
                o->yaw = a;
                o->dist = n;
            }
            o->eye.vx = p20.vx + (func_8002FC40(a) * n >> 12);
            o->eye.vy = p20.vy + *pc;
            o->eye.vz = p20.vz + (func_8002FB70(a) * n >> 12);
            o->at = p20;
            pc++;
            break;
        case 17:
            a = (*pc++ << 12) / 360;
            n = *pc;
            // volatile: schedules the o->aim load ahead of the *pc load; needed for the byte match
            Camera_GetAimPoint_8004B914(o, *(volatile u8 *)&o->aim, &p30);
            pc++;
            if (o->aim == 0) {
                o->dist = n;
            }
            o->yaw = a;
            o->eye.vx = p30.vx + (func_8002FC40(a) * n >> 12);
            o->eye.vy = p30.vy + *pc;
            pc++;
            o->eye.vz = p30.vz + (func_8002FB70(a) * n >> 12);
            Camera_GetAimPoint_8004B914(o, o->aim, &o->at);
            break;
        case 5:
            Camera_GetAimPoint_8004B914(o, o->aim, (SVECTOR *)scr);
            break;
        case 2:
            done = 1;
            Camera_Free_800472B0(o->slot);
            break;
        case 19:
            v3 = *pc++;
            o->mode = 5;
            o->duration = v3;
            o->timer = v3;
            done = 1;
            o->orbitSpeed = (*pc++ << 12) / 360;
            o->vel.vx = *pc++;
            o->vel.vy = *pc++;
            break;
        case 18:
            v4 = *pc;
            o->mode = 7;
            o->duration = v4;
            o->timer = v4;
            Camera_GetAimPoint_8004B914(o, o->aim, &p38);
            pc++;
            p38.vx -= o->eye.vx;
            p38.vy -= o->eye.vy;
            p38.vz -= o->eye.vz;
            func_80030200(&p38, &p38);
            o->ofs = p38;
            a = *pc;
            o->vel.vx = p38.vx * a >> 12;
            o->vel.vy = p38.vy * a >> 12;
            done = 1;
            pc++;
            o->vel.vz = p38.vz * a >> 12;
            break;
        case 23:
            v5 = *pc++;
            done = 1;
            o->duration = v5;
            o->timer = v5;
            o->motionHook = *(u8 *)pc;
            pc++;
            break;
        case 6:
            o->mode = 2;
            v6 = *pc++;
            done = 1;
            o->duration = v6;
            o->timer = v6;
            break;
        case 7:
        case 8:
            v7 = *pc++;
            done = 1;
            o->mode = 3;
            o->duration = v7;
            o->timer = v7;
            break;
        case 9:
            v8 = *pc++;
            o->mode = 1;
            done = 1;
            o->duration = v8;
            o->timer = v8;
            break;
        case 20:
        case 25:
            v9 = *pc;
            o->mode = 8;
            o->duration = v9;
            o->timer = v9;
            pc++;
            if (op != 20) {
                o->mode = 9;
            }
            o->eye.vx = *pc++;
            done = 1;
            o->eye.vy = *pc++;
            o->eye.vz = *pc++;
            o->ofs.vx = *pc++;
            o->ofs.vy = *pc++;
            o->ofs.vz = *pc;
            o->anchor = o->eye;
            pc++;
            break;
        case 24:
            D_800F4670_cameraEye.x = *pc++;
            D_800F4670_cameraEye.y = *pc++;
            D_800F4670_cameraEye.z = *pc++;
            Camera_ResetFollowToEye_80049534();
            break;
        }
    } while (done == 0);
    o->script = pc;
}
