typedef unsigned char u8;
typedef unsigned int u32;

typedef struct ShipPartyMenuDropListTaskResource {
    u8 state_00[0x18];
    u8 flags_18;
    u8 state_19[0x0B];
    u32 value_24;
    u32 value_28;
} ShipPartyMenuDropListTaskResource;

typedef struct ShipPartyMenuDropListTaskSharedState {
    u8 state_00[0x0C];
    ShipPartyMenuDropListTaskResource *resource_0C;
} ShipPartyMenuDropListTaskSharedState;

extern ShipPartyMenuDropListTaskSharedState ship_battle_menu;
extern void ship_rank_panel_set_byte0(u8 value);

void ship_party_menu_drop_list_task(void) {
    ShipPartyMenuDropListTaskSharedState *state;
    ShipPartyMenuDropListTaskResource *resource;

    ship_rank_panel_set_byte0(1);
    state = &ship_battle_menu;
    if (state != 0) {
        resource = state->resource_0C;
        if (resource != 0) {
            if (resource != 0) {
                resource->value_24 = 0;
                resource->value_28 = 0;
                resource->flags_18 |= 0x40;
            }
            state->resource_0C = 0;
        }
    }
}
