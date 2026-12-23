/* Room tour (docs/mods/room-tour.md): a key goes to the next room of the game, Shift walks through walls. Changes the game. */
#ifndef SOE_ROOM_TOUR_H
#define SOE_ROOM_TOUR_H

/* Once per field tick, at $8E:E45C, before the mods that hold no clip themselves. Nothing while the feature is off. */
void SoeRoomTourFieldFrame(void);

#endif
