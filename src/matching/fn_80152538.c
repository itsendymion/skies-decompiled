typedef unsigned int u32;

typedef struct ShipRouteOwnerEffectSlotState {
    void *first_00;
    void *second_04;
    void *third_08;
    u32 value_0C;
    u32 value_10;
    u32 value_14;
    u32 value_18;
    u32 value_1C;
    u32 value_20;
    u32 value_24;
} ShipRouteOwnerEffectSlotState;

extern void *memset(void *destination, int value, unsigned int size);

void ship_route_owner_effect_slot(ShipRouteOwnerEffectSlotState *state,
                 void *first, void *second, void *third) {
    memset(state, 0, sizeof(ShipRouteOwnerEffectSlotState));
    state->first_00 = first;
    state->second_04 = second;
    state->third_08 = third;
}
