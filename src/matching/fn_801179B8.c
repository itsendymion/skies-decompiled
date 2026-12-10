typedef signed int s32;
typedef signed short s16;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct RouteResource {
    u8 pad_00[0x12];
    u16 type_12;
} RouteResource;

typedef struct RouteDescriptor {
    u8 pad_00[0x10];
    RouteResource *resource_10;
} RouteDescriptor;

typedef struct RouteState {
    u8 pad_000[0xB4];
    f32 value_B4;
    f32 value_B8;
    f32 value_BC;
    s32 value_C0;
    s32 value_C4;
    s32 value_C8;
    u8 pad_0CC[0xA0];
    s16 value_16C;
    u16 pad_16E;
    u16 value_170;
    u16 value_172;
    u8 pad_174[0x50];
    RouteDescriptor *descriptor_1C4;
} RouteState;

extern RouteResource *selected_stop_volume;
extern RouteResource *climb_end_volume;
extern u8 event_flag_bits[];

extern s32 player_action_class(void);

s32 player_climb_end_at_volume(RouteState *state, RouteResource *resource)
{
    u16 current;

    switch (resource->type_12) {
    case 0x28:
        if (player_action_class() != 0) {
            break;
        }

        selected_stop_volume = resource;
        state->value_B4 = state->value_B8 = state->value_BC =
            state->value_C0 = state->value_C4 = state->value_C8 =
                state->value_16C = 0;
        state->value_170 = 0x15;
        state->value_172 = 0;
        return 1;

    case 0x30:
        current = state->value_170;
        if (player_action_class() != 3) {
            break;
        }
        if (current == 0x0F) {
            break;
        }
        if (current == 0x10) {
            break;
        }
        if (current == 0x14) {
            break;
        }

        state->value_170 = 0x14;
        state->value_172 = 0;
        state->descriptor_1C4->resource_10 = resource;
        climb_end_volume = resource;
        return 1;

    case 0x22:
    case 0x23:
        current = state->value_170;
        if (player_action_class() != 2) {
            break;
        }
        if (current == 0x0A) {
            break;
        }
        if (current == 0x0B) {
            break;
        }
        if (current == 0x0C) {
            break;
        }
        if (current == 0x0E) {
            break;
        }

        state->value_170 = 0x0E;
        state->value_172 = 0;
        state->descriptor_1C4->resource_10 = resource;
        climb_end_volume = resource;
        return 1;

    case 0x0E:
    case 0x0F:
    case 0x10:
        current = state->value_170;
        if (player_action_class() != 1) {
            break;
        }
        if (current == 0x05) {
            break;
        }
        if (current == 0x09) {
            break;
        }
        if (current == 0x06) {
            break;
        }

        *(u32 *)(event_flag_bits + 0x88) &= ~1U;
        state->value_170 = 0x06;
        state->value_16C = 0;
        state->descriptor_1C4->resource_10 = resource;
        climb_end_volume = resource;
        return 1;
    }

    return 0;
}
