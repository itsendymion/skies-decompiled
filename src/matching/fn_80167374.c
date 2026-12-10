typedef int s32;

typedef struct Fn80167374Counters {
    unsigned char pad_00[0x14];
    s32 first_14;
    s32 second_18;
} Fn80167374Counters;

typedef struct Fn80167374Node {
    unsigned char pad_00[0x2C];
    Fn80167374Counters *counters_2C;
} Fn80167374Node;

typedef struct Fn80167374State {
    unsigned char pad_00[0x54];
    s32 pending_54;
    s32 pending_58;
    unsigned char pad_5C[4];
    s32 first_delta_60;
    s32 second_delta_64;
    unsigned char pad_68[0x1C];
    Fn80167374Node *node_84;
} Fn80167374State;

typedef struct Fn80167374Object {
    unsigned char pad_00[0x1D8];
    Fn80167374State *state_1D8;
} Fn80167374Object;

void actor_angle_deltas_discard(Fn80167374Object *object) {
    Fn80167374State *state = object->state_1D8;

    if (state == 0) {
        return;
    }
    if (state->node_84 == 0) {
        return;
    }
    if (state->node_84->counters_2C == 0) {
        return;
    }

    state->node_84->counters_2C->first_14 -= state->first_delta_60;
    state->node_84->counters_2C->second_18 -= state->second_delta_64;
    state->pending_58 = 0;
    state->pending_54 = 0;
    state->second_delta_64 = 0;
    state->first_delta_60 = 0;
}
