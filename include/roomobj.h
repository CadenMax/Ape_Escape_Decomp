#ifndef ROOMOBJ_H
#define ROOMOBJ_H

// The room's gimmick data, pointed to by the Game block (include/game.h) and set
// by Room_Enter_80031B80 from the room file. Evidence: docs/room-objects.md.

// A room object: one collision box (lift, door, platform, switch, camera area...)
// in D_800EC410.roomObjs[roomObjCount], 0x38 bytes each (func_800734B0 steps
// `i * 56`, several stage modules `idx * 0x38`). func_80088B98 runs
// D_800B3404[kind & 0xFF](obj, i) on each one every frame, and the collision
// queries (func_80078CFC, func_80079328, func_800734B0) test them by `shape`.
// Fields 0x0C, 0x1A-0x1C, 0x22 and 0x2A-0x36 are per-kind scratch.
typedef struct RoomObj {
    s16 x;                  // 0x00 position: the box spans x +- sizeX, z +- sizeZ,
    s16 y;                  // 0x02 y - sizeY .. y (func_80079328)
    s16 z;                  // 0x04
    s16 sizeX;              // 0x06 half-width (radius for round shapes)
    s16 sizeY;              // 0x08 height
    s16 sizeZ;              // 0x0A half-depth
    s16 unkC;               // 0x0C per kind (the orbit phase in func_800896D0)
    s16 model;              // 0x0E index into D_800B4E24 (RoomModel), -1 = none
    u16 shape;              // 0x10 collision shape: bits 12-15 pick the D_800B21E8 test, low byte the sub-shape
    u16 kind;               // 0x12 low byte indexes D_800B3404 (9 = camera area), bits 8-11 motion axis/mode, bits 12-15 direction
    u16 colFlags;           // 0x14 collision flags (0x8000 to func_80079A88, 0x2000 = not for query mode 2)
    u16 surface;            // 0x16 surface code the collision query returns (func_80078CFC); func_8005BBB8 maps it to a sound
    u16 flags;              // 0x18 low nibble mode (1 = links only, 3 = off), bit 8 link latch, bit 15 busy (moving)
    s16 unk1A;              // 0x1A per kind (the orbit radius in func_800896D0)
    s16 unk1C;              // 0x1C per kind (orbit period, looping-sound handle)
    s16 contact;            // 0x1E -1 each frame (func_800724DC), else the query code of what touched it (func_80078CFC)
    u16 areaMask;           // 0x20 OR of the area bits under the footprint corners (func_80088ACC)
    s16 unk22;              // 0x22 probably an anchor index (parent room object, path node)
    s16 baseX;              // 0x24 rest position: x/y/z saved when a gimmick starts moving
    s16 baseY;              // 0x26
    s16 baseZ;              // 0x28
    s16 unk2A;              // 0x2A per kind: spin rates (func_8008B308), camera-area angles (func_80079858)
    s16 unk2C;              // 0x2C
    s16 unk2E;              // 0x2E
    s16 link;               // 0x30 first node in D_800EC410.links (func_8008B8D8), -1 = none
    s16 unk32;              // 0x32 per kind: often the original sizeX/Y/Z, or counters
    s16 unk34;              // 0x34
    s16 unk36;              // 0x36
} RoomObj;

// A gimmick entry: D_800EC410.spawnEntries, 0x18 bytes each (func_8005B150 copies
// one as a 12-halfword struct). The entries come in groups (SpawnGroup); group i
// belongs to handler i of the room's table D_800AF948[room], and func_8005B558
// (room start) / func_8005B6AC (every frame) call that handler with each entry of
// the group. So the gimmick handlers in main and in the stage modules take a
// SpawnEntry *. func_8008FD10(idx, from) triggers entry idx. Fields 0x06-0x14 are per type.
typedef struct SpawnEntry {
    s16 type;               // 0x00 gimmick type (the switch in func_8008FD10)
    s16 state;              // 0x02
    s16 roomObj;            // 0x04 index into D_800EC410.roomObjs
    s16 unk6;               // 0x06 per type: timer / progress
    s16 unk8;               // 0x08 per type (a direction 0-7 for doors, func_8008F800)
    s16 unkA;               // 0x0A per type
    s16 unkC;               // 0x0C per type; types 5 and 27 trigger entry unkC (func_8008FD10)
    s16 unkE;               // 0x0E per type
    s16 unk10;              // 0x10 per type
    s16 unk12;              // 0x12 per type
    s16 unk14;              // 0x14 per type
    s16 count;              // 0x16 counter other entries read (threshold tests, func_8008F61C weight, func_80092F54)
} SpawnEntry;

// D_800EC410.spawnGroups[spawnGroupCount]: 8 bytes each (func_8005AE18, func_8005B338, func_8005B558).
typedef struct SpawnGroup {
    s16 count;              // 0x00 entries in the group
    s16 unk2;               // 0x02 cleared by func_8005B558
    s16 first;              // 0x04 index of the first entry in spawnEntries
    s16 unk6;               // 0x06
} SpawnGroup;

#endif
