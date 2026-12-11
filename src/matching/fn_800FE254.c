typedef signed int s32;
typedef unsigned int u32;

typedef struct RouteCounterAdvanceInGroupTableOwner {
    unsigned char pad_00[0x10];
    u32 *values_10;
} RouteCounterAdvanceInGroupTableOwner;

typedef struct RouteCounterAdvanceInGroupState {
    unsigned char pad_000[0x1C8];
    RouteCounterAdvanceInGroupTableOwner *owner_1C8;
    unsigned char pad_1CC[0x44];
    s32 current_210;
    s32 direction_214;
    s32 table_index_218;
} RouteCounterAdvanceInGroupState;

s32 route_counter_advance_in_group(RouteCounterAdvanceInGroupState *state)
{
    RouteCounterAdvanceInGroupTableOwner *owner;
    u32 *values;
    s32 i;
    s32 base;
    s32 count;
    s32 next;

    owner = state->owner_1C8;
    base = state->table_index_218 + 1;
    values = owner->values_10;
    count = values[base];

    if (values[9] == 1) {
        if (state->direction_214 != 0) {
            if (state->current_210 == 0) {
                state->direction_214 = 0;
                state->current_210 = 1;
            } else {
                state->current_210--;
            }
        } else {
            next = state->current_210 + 1;
            if ((u32)next == values[14]) {
                state->direction_214 = 1;
                state->current_210--;
            } else {
                state->current_210 = next;
            }
        }
    } else {
        next = state->current_210 + 1;
        if ((u32)next < values[14]) {
            state->current_210 = next;
        } else {
            state->current_210 = 0;
        }
    }

    for (i = 0; i < count; i++) {
        if ((u32)state->current_210 ==
            state->owner_1C8->values_10[base + i + 1]) {
            return 1;
        }
    }
    return 0;
}
