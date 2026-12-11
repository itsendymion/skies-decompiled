typedef float f32;
typedef unsigned int u32;

typedef struct PlayerShipRoutePlaceVector {
    f32 x;
    f32 y;
    f32 z;
} PlayerShipRoutePlaceVector;

typedef struct PlayerShipRoutePlaceState {
    char pad0[0x38];
    f32 x;
    f32 y;
    f32 z;
    char pad44[0x4];
    u32 value;
} PlayerShipRoutePlaceState;

extern PlayerShipRoutePlaceState *player_actor;

/* Places the player ship route (player_actor): optional position into
 * +0x38..+0x40 and optional Y angle into +0x48. Used by map_exit_route_task. */
void player_ship_route_place(PlayerShipRoutePlaceVector *vector, u32 *value) {
    PlayerShipRoutePlaceState *state = player_actor;

    if (state == 0) {
        return;
    }

    if (vector != 0) {
        state->x = vector->x;
        player_actor->y = vector->y;
        player_actor->z = vector->z;
    }

    if (value != 0) {
        player_actor->value = *value;
    }
}
