typedef int s32;

typedef struct Fn800CF944State {
    char pad0[0x1BC];
    void *callback_state;
} Fn800CF944State;

extern Fn800CF944State *player_actor;
extern s32 collision_lists_touch(void *arg0, void *arg1);

/* Returns collision_lists_touch(list, player +0x1BC): non-zero when the object's
 * list matches the player's. 0 without a player or player list. */
s32 player_collision_list_touches(void *arg0) {
    Fn800CF944State *state = player_actor;
    s32 result = 0;

    if (state != 0) {
        void *callback_state = state->callback_state;

        if (callback_state != 0) {
            result = collision_lists_touch(arg0, callback_state);
        }
    }

    return result;
}
