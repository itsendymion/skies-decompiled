typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned short u16;

#pragma fp_contract on

typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct GlobalView {
    u8 pad_00[0x38];
    float x_38;
    float y_3C;
    float z_40;
} GlobalView;

typedef struct InnerState {
    u8 pad_000[0x38];
    float x_38;
    float y_3C;
    float z_40;
    u8 pad_044[0x114];
    Vec3 vector_158;
    u8 pad_164[0x16];
    u16 message_17A;
    u8 pad_17C[0x3C];
    void *resource_1B8;
    u8 pad_1BC[0x50];
    int value_20C;
    u8 pad_210[0x3C];
    float scale_24C;
    float angle_250;
    float min_x_254;
    float min_z_258;
} InnerState;

typedef struct Controller {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0x0A];
    InnerState *inner_24;
    u8 pad_28[0x1A0];
    u16 message_1C8;
} Controller;

extern GlobalView *player_actor;
extern int player_ship_placed;
extern u32 event_flag_bits[];
extern const char ground_trigger_message[];
extern const float lbl_8034B5A8;
extern void ground_trigger_setup(Controller *self, InnerState *inner);
extern int ground_floor_position(Vec3 *position, void *resource);
extern void ship_push_add(void *object, float angle);
extern float math_signed_sqrt(double value);
extern void debug_print_compiled_out(const char *format, ...);
extern void arena_free_list0_clone(void *resource);
extern void route_task_release(Controller *self);

void ground_trigger_task(Controller *self) {
    InnerState *inner;
    float x;
    float z;
    int result;

    inner = self->inner_24;

    switch (self->state_19) {
    case 0:
    case 1:
    case 0xFE:
        if (player_actor == 0 || player_ship_placed == 0) {
            self->state_19 = 1;
            return;
        }
        /* Fall through. */
    case 2:
        ground_trigger_setup(self, inner);
        return;

    case 3: {
        u32 active;

        if (inner->value_20C >= 0) {
            active = event_flag_bits[((u32)inner->value_20C) >> 5] &
                     (1 << (((u32)inner->value_20C) & 0x1F));
            active = (u32)(-active | active) >> 31;
            if (active != 0) {
                result = 0;
                goto state3_result;
            }
        }
        if (inner->min_x_254 < player_actor->y_3C ||
            inner->min_z_258 > player_actor->y_3C) {
            result = 0;
        } else {
            Vec3 position;
            position.x = player_actor->x_38;
            position.y = player_actor->y_3C;
            position.z = player_actor->z_40;
            result = ground_floor_position(&position, inner->resource_1B8);
        }
state3_result:
        if (result == 0) {
            return;
        }

        ship_push_add((u8 *)inner + 0x158, inner->angle_250);
        return;
    }

    case 4: {
        u32 active;

        if (inner->value_20C >= 0) {
            active = event_flag_bits[((u32)inner->value_20C) >> 5] &
                     (1 << (((u32)inner->value_20C) & 0x1F));
            active = (u32)(-active | active) >> 31;
            if (active != 0) {
                result = 0;
                goto state4_result;
            }
        }
        if (inner->min_x_254 < player_actor->y_3C ||
            inner->min_z_258 > player_actor->y_3C) {
            result = 0;
        } else {
            Vec3 position;
            position.x = player_actor->x_38;
            position.y = player_actor->y_3C;
            position.z = player_actor->z_40;
            result = ground_floor_position(&position, inner->resource_1B8);
        }
state4_result:
        if (result == 0) {
            return;
        }

        x = player_actor->z_40 - inner->z_40;
        z = player_actor->x_38 - inner->x_38;
        {
            float squared_distance = z * z + x * x;
            if (lbl_8034B5A8 < squared_distance) {
                float distance = math_signed_sqrt(squared_distance);
                float scale = inner->scale_24C / distance;
                inner->vector_158.x = z * scale;
                inner->vector_158.z = x * scale;
                ship_push_add((u8 *)inner + 0x158, inner->angle_250);
            }
        }
        return;
    }

    case 5:
        debug_print_compiled_out(ground_trigger_message, inner->message_17A);
        return;

    default:
        if (inner->resource_1B8 != 0) {
            arena_free_list0_clone(inner->resource_1B8);
            inner->resource_1B8 = 0;
        }
        route_task_release(self);
        return;
    }
}
