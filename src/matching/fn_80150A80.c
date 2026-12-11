typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;

typedef struct ShipRouteResetProgressRoot {
    u8 pad_00[0x10];
    u8 *data_10;
} ShipRouteResetProgressRoot;

typedef struct ShipRouteResetProgressState {
    s32 field_00;
    s32 field_04;
    u32 field_08;
    u32 field_0C;
    u8 pad_10[0x0C];
    u32 field_1C;
    u32 field_20;
    u32 field_24;
    u32 field_28;
    u32 field_2C;
    u8 pad_30[8];
    void *field_38;
    u32 field_3C;
    u32 field_40;
    u32 field_44;
    u32 field_48;
    u8 pad_4C[8];
    void *field_54;
    u8 pad_58[0x0C];
    u32 field_64;
    u32 field_68;
} ShipRouteResetProgressState;

extern ShipRouteResetProgressRoot *route_owners[2];
extern void *memset(void *dest, int value, unsigned long size);

void ship_route_reset_progress(ShipRouteResetProgressState *state)
{
    memset(state, 0, 0x6C);

    state->field_38 = route_owners[0]->data_10 + 0x9C0;
    state->field_20 = 0;
    state->field_54 = route_owners[1]->data_10 + 0x9C0;
    state->field_3C = 1;
    state->field_1C = 0;
    state->field_00 = -1;
    state->field_24 = 6;
    state->field_28 = 0;
    state->field_2C = 0;
    state->field_40 = 6;
    state->field_44 = 0;
    state->field_48 = 0;
    state->field_04 = -1;
    state->field_08 = 0;
    state->field_0C = 0;
    state->field_64 = 0;
    state->field_68 = 0;
}
