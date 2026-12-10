typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct Fn800E2D0CTypeData {
    s32 type;
    char pad_04[0x20];
    s32 value_24;
    s32 value_28;
    s32 value_2C;
    s32 value_30;
    u32 value_34;
} Fn800E2D0CTypeData;

typedef struct Fn800E2D0CContainer {
    char pad_00[0x10];
    Fn800E2D0CTypeData *type_data;
} Fn800E2D0CContainer;

typedef struct Fn800E2D0CState {
    char pad_00[0x1C8];
    Fn800E2D0CContainer *container;
} Fn800E2D0CState;

static inline s32 fn_800E2D0CAdd(s32 left, s32 right) {
    return left + right;
}

void minimap_point_from_world(s32 mode, Fn800E2D0CState *state, f32 *out_x,
                 f32 *out_y, f32 x, f32 y, f32 z) {
    s32 value;
    s32 previous;
    f32 normalized_y;
    f32 normalized_x;

    if (state->container->type_data->type > 8) {
        value = state->container->type_data->value_24;
    } else {
        value = 0;
    }
    previous = value;
    value = fn_800E2D0CAdd((state->container->type_data->type > 10
                                ? state->container->type_data->value_2C
                                : 0),
                           previous);
    normalized_x = (f32)value;

    if (state->container->type_data->type > 9) {
        value = state->container->type_data->value_28;
    } else {
        value = 0;
    }
    previous = value;
    value = fn_800E2D0CAdd((state->container->type_data->type > 11
                                ? state->container->type_data->value_30
                                : 0),
                           previous);
    normalized_y = (f32)value;

    if (mode == 0) {
        u32 divisor;

        if (state->container->type_data->type > 12) {
            divisor = state->container->type_data->value_34;
        } else {
            divisor = 0;
        }
        *out_x = normalized_x + x / (f32)divisor;

        if (state->container->type_data->type > 12) {
            divisor = state->container->type_data->value_34;
        } else {
            divisor = 0;
        }
        *out_y = normalized_y + z / (f32)divisor;
    } else if (mode == 1) {
        u32 divisor;

        if (state->container->type_data->type > 12) {
            divisor = state->container->type_data->value_34;
        } else {
            divisor = 0;
        }
        *out_x = normalized_x + x / (f32)divisor;

        if (state->container->type_data->type > 12) {
            divisor = state->container->type_data->value_34;
        } else {
            divisor = 0;
        }
        *out_y = normalized_y - y / (f32)divisor;
    } else if (mode == 2) {
        u32 divisor;

        if (state->container->type_data->type > 12) {
            divisor = state->container->type_data->value_34;
        } else {
            divisor = 0;
        }
        *out_x = normalized_x + z / (f32)divisor;

        if (state->container->type_data->type > 12) {
            divisor = state->container->type_data->value_34;
        } else {
            divisor = 0;
        }
        *out_y = normalized_y - y / (f32)divisor;
    } else if (mode == 3) {
        u32 divisor;

        if (state->container->type_data->type > 12) {
            divisor = state->container->type_data->value_34;
        } else {
            divisor = 0;
        }
        *out_x = normalized_x - z / (f32)divisor;

        if (state->container->type_data->type > 12) {
            divisor = state->container->type_data->value_34;
        } else {
            divisor = 0;
        }
        *out_y = normalized_y - y / (f32)divisor;
    } else if (mode == 4) {
        u32 divisor;

        if (state->container->type_data->type > 12) {
            divisor = state->container->type_data->value_34;
        } else {
            divisor = 0;
        }
        *out_x = normalized_x - z / (f32)divisor;

        if (state->container->type_data->type > 12) {
            divisor = state->container->type_data->value_34;
        } else {
            divisor = 0;
        }
        *out_y = normalized_y - y / (f32)divisor;
    }
}
