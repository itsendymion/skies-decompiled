typedef signed int s32;
typedef unsigned char u8;

extern u8 *player_actor;

extern s32 actor_has_script_target(u8 *state);
extern void rotation_turn_fixed_pair_reversed(float *output_a, float *output_b,
                        float *transform);

void camera_basis_from_player(float *output_a, float *output_b) {
    u8 *state;

    if ((state = player_actor) != 0) {
        if (actor_has_script_target(state) != 0 &&
            *(u8 **)(state + 0x1D8) != 0 &&
            *(u8 **)(*(u8 **)(state + 0x1D8) + 8) != 0) {
            state = *(u8 **)(*(u8 **)(state + 0x1D8) + 8);
        }
        rotation_turn_fixed_pair_reversed(output_a, output_b, (float *)(state + 0x44));
    }
}
