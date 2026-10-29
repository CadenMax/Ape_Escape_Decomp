// boss.c: the boss-room hooks (which of the five boss rooms this is, and the boss overlay's init, camera
// and update calls for it), 0x8005AB20-0x8005ADA8, Boss_RoomId .. Boss_Update in address order. One of
// the developers' original files, recovered from the link layout: nop padding closes the text on both
// sides (3 words after EnemyShots_Update, 2 before Mechanisms_ClearSavedStates at 0x8005ADB0); its
// rodata (three jump tables from jtbl_800A5440, then 12 bytes of pad) and data (D_800AF920_bossOff) are
// its own (build/tu-map/main.tsv).
#include "ctx.h"
#include "game.h"
#include "room.h"

extern void func_8013DC68(void);
extern void func_8013D1AC(void);
extern void func_8013DAE8(void);
extern void func_8013DF90(void);
extern void func_8013DA10(void);
extern s32 func_801402D8(s32);
extern s32 func_8013D57C(s32);
extern s32 func_80143854(s32);
extern s32 func_8013F1AC(s32);
extern s32 func_8013E4B4(s32);
extern void func_80140D60(void);
extern void func_8013FD74(void);
extern void func_80140A60(void);
extern void func_8013FA2C(void);
extern void func_8013F464(void);

// Data other files use too (declared in their headers), defined in the file that owns it.
u8 D_800AF920_bossOff = 0;

// Not a room id: returns the boss hook index 1-5 for the current room (0x44, 0x53, 0x56, 0x46, 0x57), else 0.
s32 Boss_RoomId_8005AB20(void) {
    u16 v = D_800EC410_game.room;

    if (v == ROOM_BUILDC2) {
        return BOSS_BUILDC2;
    }

    if (v == ROOM_AMUSEF6) {
        return BOSS_AMUSEF6;
    }

    if (v == ROOM_AMUSEF9) {
        return BOSS_AMUSEF9;
    }

    if (v == ROOM_AMUSEB1) {
        return BOSS_AMUSEB1;
    }

    if (v == ROOM_EXSTG1) {
        return BOSS_EXSTG1;
    }

    return BOSS_NONE;
}

// True in room 0x53 (AMUSEF6, boss room 2). Camera_StartSlingshotAim refuses to start the aim there.
s32 Boss_DenySlingshotAim_8005AB8C(void) {
    return D_800EC410_game.room == ROOM_AMUSEF6;
}

void Boss_Init_8005ABB0(void) {
    D_800AF920_bossOff = 0;

    switch (Boss_RoomId_8005AB20()) {
    case BOSS_BUILDC2:
        func_8013DC68();
        break;
    case BOSS_AMUSEF6:
        func_8013D1AC();
        break;
    case BOSS_AMUSEF9:
        func_8013DAE8();
        break;
    case BOSS_AMUSEB1:
        func_8013DF90();
        break;
    case BOSS_EXSTG1:
        func_8013DA10();
        break;
    }
}

s32 Boss_CameraFollow_8005AC48(s32 cam) {
    if (D_800AF920_bossOff == 0) {
        switch (Boss_RoomId_8005AB20()) {
        case BOSS_NONE:
            break;
        case BOSS_BUILDC2:
            func_801402D8(cam);
            return 1;
        case BOSS_AMUSEF6:
            if (func_8013D57C(cam) != 0) {
                return 1;
            }
            break;
        case BOSS_AMUSEF9:
            if (func_80143854(cam) != 0) {
                return 1;
            }
            break;
        case BOSS_AMUSEB1:
            if (func_8013F1AC(cam) != 0) {
                return 1;
            }
            break;
        case BOSS_EXSTG1:
            if (func_8013E4B4(cam) != 0) {
                return 1;
            }
            break;
        }
    }

    return 0;
}

void Boss_Update_8005AD08(void) {
    if (D_800AF920_bossOff == 0) {
        switch (Boss_RoomId_8005AB20()) {
        case BOSS_BUILDC2:
            func_80140D60();
            break;
        case BOSS_AMUSEF6:
            func_8013FD74();
            break;
        case BOSS_AMUSEF9:
            func_80140A60();
            break;
        case BOSS_AMUSEB1:
            func_8013FA2C();
            break;
        case BOSS_EXSTG1:
            func_8013F464();
            break;
        }
    }
}
