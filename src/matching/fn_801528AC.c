typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef float f32;

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct Matrix34 {
    f32 m[4][4];
} Matrix34;

typedef struct Rotation3 {
    s32 x;
    s32 y;
    s32 z;
} Rotation3;

typedef struct ShipCannonDisplayFireModel {
    u8 pad_000[0x38];
    Vec3 position;
    Rotation3 rotation;
    u8 pad_050[0x19C];
    u8 enabled_1EC;
    u8 index_1ED;
    u8 enabled_1EE;
    u8 clear_1EF;
    u8 value_1F0;
    u8 value_1F1;
    u8 pad_1F2[0x3A];
    s16 value_22C;
    s16 value_22E;
    s16 enabled_230;
} ShipCannonDisplayFireModel;

typedef struct ShipCannonDisplayFireOwner {
    u8 pad_000[0x24];
    ShipCannonDisplayFireModel *model;
} ShipCannonDisplayFireOwner;

typedef struct ShipCannonDisplayFireState {
    s32 active;
} ShipCannonDisplayFireState;

typedef struct ShipCannonDisplayFireSelf {
    s32 value_00;
    u8 pad_004[4];
    s32 index_008;
    Vec3 source_00C;
    Vec3 input_018;
    u8 pad_024[4];
    ShipCannonDisplayFireOwner *owner_028;
    s32 active_02C;
    u8 pad_030[4];
    s32 value_034;
    u8 pad_038[4];
    s32 handle_03C;
    s32 timer_040;
    void *entry_044;
    s32 value_048;
    u8 pad_04C[4];
    s32 value_050;
    u8 pad_054[4];
    s32 value_058;
    u8 pad_05C[0x0C];
    void *counters_068;
    ShipCannonDisplayFireState *state_06C;
} ShipCannonDisplayFireSelf;

extern Vec3 ship_cannon_fire_point;
extern Vec3 ship_cannon_fire_zero;

extern s32 script_request_queue_tag1(s32 identifier);
extern void render_matrix_transform_point(void *matrix, Vec3 *in, Vec3 *out);
extern void render_matrix_copy(Matrix34 *out, void *matrix);
extern void render_matrix_clear_translation(Matrix34 *matrix);
extern void direction_to_masked_rotation(Rotation3 *out, Vec3 *vector);
extern void ship_emitter_arm(ShipCannonDisplayFireState *state, Vec3 *position,
                        s32 *words, s32 value);

void ship_cannon_display_fire(ShipCannonDisplayFireSelf *self, void *matrix, s32 value, s32 enabled) {
    Vec3 in = ship_cannon_fire_point;
    Vec3 out = ship_cannon_fire_zero;
    Rotation3 rotation;
    Matrix34 localMatrix;

    if (self->entry_044 != 0) {
        script_request_queue_tag1(self->handle_03C);
        self->timer_040 = 0xB4;
    }

    render_matrix_transform_point(matrix, &self->source_00C, &self->input_018);
    if (self->active_02C != 0) {
        self->owner_028->model->position.x = self->input_018.x;
        self->owner_028->model->position.y = self->input_018.y;
        self->owner_028->model->position.z = self->input_018.z;

        render_matrix_copy(&localMatrix, matrix);
        render_matrix_clear_translation(&localMatrix);
        render_matrix_transform_point(&localMatrix, &in, &out);

        out.x = -out.x;
        out.y = -out.y;
        out.z = -out.z;
        direction_to_masked_rotation(&rotation, &out);
        self->owner_028->model->rotation.x = rotation.x;
        self->owner_028->model->rotation.y = rotation.y;
        self->owner_028->model->rotation.z = rotation.z;
        self->owner_028->model->enabled_1EC = 1;
        self->owner_028->model->index_1ED = self->index_008;
        self->owner_028->model->enabled_1EE = 0;
        self->owner_028->model->clear_1EF = 0;
        self->owner_028->model->value_1F0 = self->value_048;
        self->owner_028->model->value_1F1 = self->value_00;
        self->owner_028->model->value_22C = self->value_034;
        if (enabled != 0) {
            self->owner_028->model->value_22E = self->value_058;
            self->owner_028->model->enabled_230 = 1;
        } else {
            self->owner_028->model->value_22E = self->value_050;
            self->owner_028->model->enabled_230 = 0;
        }

        ship_emitter_arm(self->state_06C, &self->input_018, &rotation.x, value);
        {
            u8 *counter;
            s32 offset;
            s32 count;

            offset = self->index_008 * 0x1C;
            counter = (u8 *)self->counters_068 + offset;
            count = *(s32 *)(counter + 0x2C);
            *(s32 *)(counter + 0x2C) = count + 1;
        }
    }
}
