// roomids.h: room ids (Game.room, the index into D_800A8290_rooms's file lists) under the developers' room codes,
// the strings of the level select's era table (bns.027800, docs/level-select.md); ids and codes as listed in
// docs/game-modes.md ("Stage overlays"), read from the room file lists in the running game. Rooms 0x34 and 0x59 have no
// code and no list; 0x63-0x67 are the attract demo rooms (0x63 + Game.demoIdx), which reuse stage overlays.
// Keep this header C89 and GCC 2.7.2-clean, like ctx.h.
#ifndef ROOMIDS_H
#define ROOMIDS_H

#define ROOM_AWORLD1 0x01   // Ancient Plain
#define ROOM_DINOWA1 0x02   // Raining Lake
#define ROOM_DINOWB1 0x03   // Dinosaur Valley
#define ROOM_DINOWB2 0x04   // Dinosaur Valley
#define ROOM_DINOWB3 0x05   // Dinosaur Valley
#define ROOM_JUNGLE1 0x06   // Jungle River
#define ROOM_JUNGLE2 0x07   // Jungle River
#define ROOM_JUNGLE3 0x08   // Jungle River
#define ROOM_JUNGLE4 0x09   // Jungle River
#define ROOM_JUNGLE5 0x0A   // Jungle River
#define ROOM_RUINSA1 0x0B   // Dark Ruins
#define ROOM_RUINSA2 0x0C   // Dark Ruins
#define ROOM_RUINSA3 0x0D   // Dark Ruins
#define ROOM_RUINSA4 0x0E   // Dark Ruins
#define ROOM_RUINSB1 0x0F   // Cryptic Relics
#define ROOM_RUINSB2 0x10   // Cryptic Relics
#define ROOM_RUINSB3 0x11   // Cryptic Relics
#define ROOM_RUINSB4 0x12   // Cryptic Relics
#define ROOM_DIMA1 0x13     // Buzz Attack (1), race
#define ROOM_KAIGAN1 0x14   // Primitive Beach
#define ROOM_KAIGAN2 0x15   // Primitive Beach
#define ROOM_SUICYU1 0x16   // Primitive Ocean
#define ROOM_SUICYU2 0x17   // Primitive Ocean
#define ROOM_WORMHL1 0x18   // Dexter's Island
#define ROOM_WORMHL2 0x19   // Dexter's Island
#define ROOM_WORMHL3 0x1A   // Dexter's Island
#define ROOM_WORMHL4 0x1B   // Dexter's Island
#define ROOM_WORMHL5 0x1C   // Dexter's Island
#define ROOM_SNOWYA1 0x1D   // Frozen Ocean
#define ROOM_SNOWYB1 0x1E   // Icicle Cave
#define ROOM_SNOWYB2 0x1F   // Icicle Cave
#define ROOM_SNOWYB3 0x20   // Icicle Cave
#define ROOM_SNOWYC1 0x21   // Monkey Hot Springs
#define ROOM_SNOWYC2 0x22   // Monkey Hot Springs
#define ROOM_SNOWYC3 0x23   // Monkey Hot Springs
#define ROOM_DIMB1 0x24     // Buzz Attack (2), race
#define ROOM_CIVILA1 0x25   // Tranquil Temple
#define ROOM_CIVILA2 0x26   // Tranquil Temple
#define ROOM_CIVILA3 0x27   // Tranquil Temple
#define ROOM_CIVILB1 0x28   // The Great Wall
#define ROOM_CIVILB2 0x29   // The Great Wall
#define ROOM_CIVILB3 0x2A   // The Great Wall
#define ROOM_CIVILB4 0x2B   // The Great Wall
#define ROOM_CIVILB5 0x2C   // The Great Wall
#define ROOM_CASTLE1 0x2D   // Trick Castle
#define ROOM_CASTLE2 0x2E   // Trick Castle
#define ROOM_CASTLE3 0x2F   // Trick Castle
#define ROOM_CASTLE4 0x30   // Trick Castle
#define ROOM_CASTLE5 0x31   // Trick Castle
#define ROOM_CASTLE6 0x32   // Trick Castle
#define ROOM_CASTLE7 0x33   // Trick Castle
#define ROOM_MACHIA1 0x35   // Urban City
#define ROOM_MACHIA2 0x36   // Urban City
#define ROOM_MACHIA3 0x37   // Urban City
#define ROOM_PLANTB1 0x38   // Specter's Factory
#define ROOM_PLANTB2 0x39   // Specter's Factory
#define ROOM_PLANTB3 0x3A   // Specter's Factory
#define ROOM_PLANTB4 0x3B   // Specter's Factory
#define ROOM_PLANTB5 0x3C   // Specter's Factory
#define ROOM_PLANTB6 0x3D   // Specter's Factory
#define ROOM_PLANTB7 0x3E   // Specter's Factory
#define ROOM_BUILDA1 0x3F   // TV Tower
#define ROOM_BUILDA2 0x40   // TV Tower
#define ROOM_BUILDA3 0x41   // TV Tower
#define ROOM_BUILDA4 0x42   // TV Tower
#define ROOM_BUILDC1 0x43   // TV Tower
#define ROOM_BUILDC2 0x44   // TV Tower boss
#define ROOM_AMUSEA1 0x45   // Specter Land
#define ROOM_AMUSEB1 0x46   // Specter Land boss (Room46Boss)
#define ROOM_AMUSEC1 0x47   // Specter Land
#define ROOM_AMUSED1 0x48   // Specter Land
#define ROOM_AMUSED2 0x49   // Specter Land
#define ROOM_AMUSED3 0x4A   // Specter Land
#define ROOM_AMUSED4 0x4B   // Specter Land
#define ROOM_AMUSED5 0x4C   // Specter Land
#define ROOM_AMUSEE1 0x4D   // Specter Land
#define ROOM_AMUSEF1 0x4E   // Specter Land
#define ROOM_AMUSEF2 0x4F   // Specter Land
#define ROOM_AMUSEF3 0x50   // Specter Land
#define ROOM_AMUSEF4 0x51   // Specter Land
#define ROOM_AMUSEF5 0x52   // Specter Land
#define ROOM_AMUSEF6 0x53   // Specter Land boss (Room53Boss)
#define ROOM_AMUSEF7 0x54   // Specter Land
#define ROOM_AMUSEF8 0x55   // Specter Land
#define ROOM_AMUSEF9 0x56   // Specter Land boss (Room56Boss)
#define ROOM_EXSTG1 0x57    // Final Get boss
#define ROOM_SELECT1 0x58   // Time Station main hall
#define ROOM_SELECT3 0x5A   // Time Station training field
#define ROOM_SELECT4 0x5B   // Time Station arcade
#define ROOM_TUTO1 0x5C     // gadget training room
#define ROOM_TUTO2 0x5D     // gadget training room
#define ROOM_TUTO3 0x5E     // gadget training room
#define ROOM_TUTO4 0x5F     // gadget training room
#define ROOM_TUTO5 0x60     // gadget training room
#define ROOM_TUTO6 0x61     // gadget training room
#define ROOM_TUTO7 0x62     // gadget training room

#endif // ROOMIDS_H
