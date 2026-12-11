typedef unsigned int u32;

typedef struct Vec3f {
    float x;
    float y;
    float z;
} Vec3f;

typedef struct BattleKeyAnimationStepOneStreamKey {
    u32 time;
    Vec3f value;
} BattleKeyAnimationStepOneStreamKey;

typedef struct BattleKeyAnimationStepOneStreamKeys {
    BattleKeyAnimationStepOneStreamKey *keys;
    char pad_04[4];
    u32 count;
} BattleKeyAnimationStepOneStreamKeys;

typedef struct BattleKeyAnimationStepOneStreamAnimation {
    BattleKeyAnimationStepOneStreamKeys *keys;
    u32 duration;
} BattleKeyAnimationStepOneStreamAnimation;

typedef struct BattleKeyAnimationStepOneStreamState {
    BattleKeyAnimationStepOneStreamAnimation *animation;
    u32 value_04;
    u32 duration_08;
    u32 index_0C;
    float value_10;
    float step_14;
    float time_18;
    Vec3f value_1C;
} BattleKeyAnimationStepOneStreamState;

extern void battle_vector_copy(float *src, float *dst);

int battle_key_animation_step_one_stream(BattleKeyAnimationStepOneStreamState *state)
{
    BattleKeyAnimationStepOneStreamKeys *key_info;
    BattleKeyAnimationStepOneStreamKey *keys;
    int result = 0;

    state->duration_08 = state->animation->duration;
    state->time_18 += state->step_14;
    if (state->time_18 >= (float)state->duration_08) {
        return 1;
    }

    key_info = state->animation->keys;
    keys = key_info->keys;
    while (key_info->count > state->index_0C) {
        if (state->time_18 == (float)keys[state->index_0C].time) {
            battle_vector_copy(&keys[state->index_0C].value.x, &state->value_1C.x);
            break;
        }

        if ((float)keys[state->index_0C].time > state->time_18) {
            float dx = keys[state->index_0C].value.x -
                keys[state->index_0C - 1].value.x;
            float dy = keys[state->index_0C].value.y -
                keys[state->index_0C - 1].value.y;
            float dz = keys[state->index_0C].value.z -
                keys[state->index_0C - 1].value.z;
            state->value_1C.x = keys[state->index_0C - 1].value.x +
                dx * state->time_18 / (float)keys[state->index_0C].time;
            state->value_1C.y = keys[state->index_0C - 1].value.y +
                dy * state->time_18 / (float)keys[state->index_0C].time;
            state->value_1C.z = keys[state->index_0C - 1].value.z +
                dz * state->time_18 / (float)keys[state->index_0C].time;
            break;
        }

        result = 2;
        state->index_0C++;
    }

    return result;
}
