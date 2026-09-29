#include "ctx.h"

typedef struct {
    u8 unk0[0x5C];
    u8 unk5C[0x14];
    u8 unk70[0x4008];
} Sub;

typedef struct {
    u32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    Sub arr[2];
    u8  pad8100[0x160];
    s16 unk8260;
    s16 unk8262;
    s16 unk8264;
    s16 unk8266;
    s16 unk8268;
    s16 unk826A;
    s16 unk826C;
} MainStruct;

typedef struct {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    u32 unkC;
    u8  pad10[0xD];
    u8  unk1D;
    u8  pad1E[0x37];
    u8  unk55;
} PadStruct;

typedef struct {
    u8  pad0[0x1C];
    s32 unk1C;
    s16 unk20;
} GameStruct;

extern MainStruct D_800EC410;
extern PadStruct D_8013FC38;
extern GameStruct D_8013F420;
extern u8 D_800F4670_cameraEye[];
extern u8 D_800F4678_cameraAt[];
extern u8 D_800E7980_viewMatrix[];
extern u8 D_800EC3F0[];
extern u8 D_8013EE38[];
extern u8 D_8013EE40[];

extern void func_801388A0(void);
extern void func_8013B8D0(void);
extern void func_801380F4(void);
extern void Camera_LookAt_80046690(void *, void *, void *, void *, s32);
extern void func_8013B4F4(void);
extern void func_801360F0(void);
extern void func_801364EC(void);
extern void func_80138A24(void);
extern void func_80138974(void);
extern void func_8013A70C(void);
extern void func_8005DF78(void);
extern void func_8008C470(void);
extern void Effects_Update_80069C4C(void);
extern void func_8006AA58(void);
extern void func_80139C38(void);
extern void func_8013A588(void);
extern void func_801398C8(void);
extern void func_80139AB4(void);
extern void func_8013B96C(void);
extern void func_8013B570(void);
extern void func_80137974(void);
extern void func_8013B18C(void);
extern void func_8013C850(void);
extern void func_80138390(s32);
extern void func_80138120(s32, s32, void *, s32);
extern void func_80138150(void);
extern void func_80138300(void);
extern void func_8013CC30(void);
extern s32 func_8013E754(void);
extern void func_8013E738(void);
extern void Sound_PlaySE_800878D0(s32);
extern s32 func_801390D8(void);
extern void func_800286EC(s32);
extern void func_8002E540(s32);
extern void func_80028F1C(void *);
extern void func_80028D50(void *);
extern void func_80028CE0(void *);
extern void Cd_Manage_800125B8(void);

typedef struct {
    u8 pad[0x28];
    s32 unk28;
} Body;
extern Body D_8013FDB0;
extern void func_8013D560(void);
extern void func_8013D07C(s32);
extern void func_8013D8F0(void);
extern void func_8013D5B0(void);
extern void func_8013D948(void);
extern void func_8013EA18(void);
extern void func_8013CDE8(void);
extern void func_8013D228(void);
extern void func_8013DB28(s32, s32);

void func_8013DBB4(void) {
    u32 pad;

    func_801388A0();
    func_8013B8D0();
    func_8013D560();
    func_8013D07C(0);
    func_8013D8F0();
    func_801380F4();
    D_800EC410.unk8260 = 0;
    D_800EC410.unk8262 = 0;
    D_800EC410.unk8264 = 0;
    D_800EC410.unk8268 = 0;
    D_800EC410.unk826A = 0;
    D_800EC410.unk826C = 0x1000;
    Camera_LookAt_80046690(D_800F4670_cameraEye, D_800F4678_cameraAt, D_800E7980_viewMatrix, D_800EC3F0, 0);
    func_8013B4F4();
    D_800EC410.unk0 = 0;
    while (1) {
        func_801360F0();
        func_801364EC();
        func_80138A24();
        func_8013D5B0();
        D_800EC410.unk0++;
        pad = (D_8013FC38.unk0 & D_8013FC38.unk4) | (D_8013FC38.unk8 & D_8013FC38.unkC);
        func_8005DF78();
        func_8008C470();
        Effects_Update_80069C4C();
        func_8006AA58();
        if (D_800EC410.unk0 < 0x700) {
            if (D_800EC410.unk0 > 0x680) {
                D_8013FDB0.unk28 -= 0x20;
            }
            func_80139C38();
        } else if (D_800EC410.unk0 < 0xA40) {
            func_8013D948();
        } else {
            func_8013EA18();
        }
        func_801398C8();
        func_8013CDE8();
        func_8013D228();
        func_8013B96C();
        if (D_800EC410.unk0 & 0x20) {
            func_8013DB28(0xC8, 0x1A);
        }
        if (pad & 0x60) {
            Sound_PlaySE_800878D0(0);
            if (D_800EC410.unk0 < 0x700) {
                D_800EC410.unk0 = 0x700;
                func_8013B8D0();
            } else if (D_800EC410.unk0 < 0xA40) {
                D_800EC410.unk0 = 0xA40;
            } else {
                break;
            }
        }
        if (D_800EC410.unk0 > 0xB80) {
            Sound_PlaySE_800878D0(0);
            break;
        }
        func_80137974();
        func_80138150();
        func_80138300();
        func_800286EC(0);
        func_8002E540(0);
        func_80028F1C(&D_800EC410.arr[D_800EC410.unkC].unk5C[0]);
        func_80028D50(&D_800EC410.arr[D_800EC410.unkC].unk0[0]);
        func_80028CE0(&D_800EC410.arr[D_800EC410.unkC].unk70[0x3FFC]);
        Cd_Manage_800125B8();
    }
    func_800286EC(0);
    func_8002E540(0);
    func_80028F1C(&D_800EC410.arr[D_800EC410.unkC].unk5C[0]);
    func_80028D50(&D_800EC410.arr[D_800EC410.unkC].unk0[0]);
    func_80028CE0(&D_800EC410.arr[D_800EC410.unkC].unk70[0x3FFC]);
}
