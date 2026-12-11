typedef unsigned int u32;
typedef signed short s16;
typedef float f32;

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct ParticleGridMoveDrawObject {
    char pad_000[0x38];
    f32 x_038;
    f32 y_03c;
    f32 z_040;
    u32 rot_044;
    u32 rot_048;
    char pad_04c[0x10];
    f32 field_05c;
    f32 field_060;
    f32 field_064;
    char pad_068[0x58];
    u32 velocity_c0;
    u32 velocity_c4;
    char pad_c8[0x1C];
    void *field_0e4;
    char pad_0e8[0x1C];
    f32 reset_x_104;
    f32 reset_y_108;
    f32 reset_z_10c;
    char pad_110[0xA8];
    void *pending_1b8;
    char pad_1bc[0x40];
    s16 field_1fc;
    char pad_1fe[0x3E];
    void *field_23c;
    char pad_240[0x0C];
    f32 field_24c;
    char pad_250[0x0C];
    void *field_25c;
    void *field_260;
} ParticleGridMoveDrawObject;

extern const f32 lbl_80349260;
extern int ground_floor_position(Vec3 *position, void *collision);
extern void arena_free_list0_clone(void *value);
extern int fade_layer_object_shown(ParticleGridMoveDrawObject *object);
extern void route_object_draw_plain_wrapped(ParticleGridMoveDrawObject *object);
extern void render_matrix_push(void);
extern void light_bank1_to_view_space(void);
extern void light_bank2_to_view_space(void);
extern void primitive_begin_points_or_lines(void *value);
extern void primitive_draw_points(void *value, s16 state, f32 amount);
extern void primitive_end_points(void);
extern void render_matrix_pop(void);

void particle_grid_move_draw(ParticleGridMoveDrawObject *object) {
    Vec3 position;

    object->x_038 += object->field_05c;
    object->y_03c += object->field_060;
    object->z_040 += object->field_064;
    object->rot_044 += object->velocity_c0;
    object->rot_048 += object->velocity_c4;

    if (object->pending_1b8 != 0) {
        position.x = object->x_038;
        position.y = object->y_03c;
        position.z = object->z_040;
        if (ground_floor_position(&position, object->pending_1b8) == 0) {
            position.x = object->reset_x_104;
            object->x_038 = position.x;
            position.z = object->reset_z_10c;
            object->z_040 = position.z;
            if (ground_floor_position(&position, object->pending_1b8) == 0) {
                object->y_03c = object->reset_y_108;
                object->velocity_c4 = 0;
                object->velocity_c0 = 0;
                object->field_064 = lbl_80349260;
                object->field_060 = lbl_80349260;
                object->field_05c = lbl_80349260;
                arena_free_list0_clone(object->pending_1b8);
                object->pending_1b8 = 0;
            }
        }
    }

    if (fade_layer_object_shown(object) != 0) {
        if (object->field_25c != 0) {
            render_matrix_push();
            light_bank1_to_view_space();
            light_bank2_to_view_space();
            primitive_begin_points_or_lines(object->field_23c);
            primitive_draw_points(object->field_260, object->field_1fc, object->field_24c);
            primitive_end_points();
            render_matrix_pop();
        }
        if (object->field_0e4 != 0) {
            route_object_draw_plain_wrapped(object);
        }
    }
}
