typedef int s32;

typedef struct ActorAngleDeltasDiscardCounters {
    unsigned char pad_00[0x14];
    s32 first_14;
    s32 second_18;
} ActorAngleDeltasDiscardCounters;

typedef struct ActorAngleDeltasDiscardNode {
    unsigned char pad_00[0x2C];
    ActorAngleDeltasDiscardCounters *counters_2C;
} ActorAngleDeltasDiscardNode;

typedef struct ActorAngleDeltasDiscardState {
    unsigned char pad_00[0x54];
    s32 pending_54;
    s32 pending_58;
    unsigned char pad_5C[4];
    s32 first_delta_60;
    s32 second_delta_64;
    unsigned char pad_68[0x1C];
    ActorAngleDeltasDiscardNode *node_84;
} ActorAngleDeltasDiscardState;

typedef struct ActorAngleDeltasDiscardObject {
    unsigned char pad_00[0x1D8];
    ActorAngleDeltasDiscardState *state_1D8;
} ActorAngleDeltasDiscardObject;

void actor_angle_deltas_discard(ActorAngleDeltasDiscardObject *object) {
    ActorAngleDeltasDiscardState *state = object->state_1D8;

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
