// room.h: the room loader (src/game/rooms/room_enter.c: entering a room, its fog, Spike's set-up) and the
// boss-room hooks (src/game/rooms/boss.c). Keep this header C89 and GCC 2.7.2-clean, like ctx.h.
#ifndef ROOM_H
#define ROOM_H

// src/game/rooms/boss.c
extern s32 Boss_RoomId_8005AB20(void);
extern s32 Boss_DenySlingshotAim_8005AB8C(void);
extern void Boss_Init_8005ABB0(void);
extern s32 Boss_CameraFollow_8005AC48(s32 cam);
extern void Boss_Update_8005AD08(void);

// src/game/rooms/room_enter.c
extern s32 Room_Enter_80031B80(s32 room, s32 entrance);
extern void Room_ApplyFog_80032418(void);

// Globals other files use too. One defined in C is defined in the file that owns it; the rest live in the image's disassembly.
extern u8 D_800AF920_bossOff;

// Boss_RoomId_8005AB20's result, code-proof: not a room id but a boss index, each returned for exactly one room (boss.c), named
// here after that room's developer code (include/roomids.h). Boss_Init / Boss_CameraFollow / Boss_Update switch on it.
#define BOSS_NONE 0
#define BOSS_BUILDC2 1  // ROOM_BUILDC2
#define BOSS_AMUSEF6 2  // ROOM_AMUSEF6
#define BOSS_AMUSEF9 3  // ROOM_AMUSEF9
#define BOSS_AMUSEB1 4  // ROOM_AMUSEB1
#define BOSS_EXSTG1 5   // ROOM_EXSTG1

#endif // ROOM_H
