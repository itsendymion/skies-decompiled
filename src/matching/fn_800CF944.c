typedef int s32;

typedef struct PlayerCollisionListTouchesState {
    char pad0[0x1BC];
    void *callback_state;
} PlayerCollisionListTouchesState;

extern PlayerCollisionListTouchesState *player_actor;
extern s32 collision_lists_touch(void *arg0, void *arg1);

/* Returns collision_lists_touch(list, player +0x1BC): non-zero when the object's
 * list matches the player's. 0 without a player or player list. */
s32 player_collision_list_touches(void *arg0) {
    PlayerCollisionListTouchesState *state = player_actor;
    s32 result = 0;

    if (state != 0) {
        void *callback_state = state->callback_state;

        if (callback_state != 0) {
            result = collision_lists_touch(arg0, callback_state);
        }
    }

    return result;
}
