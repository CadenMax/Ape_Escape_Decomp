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

// Globals other files use too (the data itself is still in the disassembly; data is not decompiled yet).
extern u8 D_800AF920_bossOff;

#endif // ROOM_H
