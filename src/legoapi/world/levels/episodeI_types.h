#pragma once

// Types shared by legoapi/world/levels/episodeI.cpp and legoapi/characters/motion/move.cpp.

// This level's view of the shared 16-byte LevFlag scratch. byte0 holds the
// pod-race progress state, byte1 the mushroom-collapse state.
struct LEVFLAGBYTES_s {
    u8 podrace_state;  // 0x00
    u8 mushroom_state; // 0x01
    u8 pad[14];        // 0x02
};

static_assert(sizeof(struct LEVFLAGBYTES_s) == 16, "LevFlag must be 16 bytes");
