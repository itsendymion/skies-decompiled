typedef signed short s16;
typedef signed int s32;
typedef float f32;

typedef struct PlayerMotionOffsetsClearState {
    unsigned char pad00[0xB4];
    f32 valueB4;
    f32 valueB8;
    f32 valueBC;
    s32 valueC0;
    s32 valueC4;
    s32 valueC8;
    unsigned char padCC[0xA0];
    s16 value16C;
} PlayerMotionOffsetsClearState;

void player_motion_offsets_clear(PlayerMotionOffsetsClearState *state) {
    state->valueB4 = state->valueB8 = state->valueBC =
        state->valueC0 = state->valueC4 = state->valueC8 =
            state->value16C = 0;
}
